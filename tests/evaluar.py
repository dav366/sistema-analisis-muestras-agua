
import json
import math
import subprocess
import tempfile
from pathlib import Path


DIRECTORIO = Path(__file__).resolve().parent
RAIZ = DIRECTORIO.parent
DIRECTORIO_JSON = DIRECTORIO / "json"

ARCHIVOS_C = [
    DIRECTORIO / "ejecutar_pruebas.c",
    RAIZ / "src" / "analisis.c",
    RAIZ / "src" / "diagnostico.c",
]

PARAMETROS = [
    "PARAM_TEMPERATURA",
    "PARAM_PH",
    "PARAM_TURBIDEZ",
    "PARAM_OXIGENO_DISUELTO",
    "PARAM_CONDUCTIVIDAD",
    "PARAM_TDS",
    "PARAM_CALCIO",
    "PARAM_MAGNESIO",
    "PARAM_HIERRO",
    "PARAM_COBRE",
    "PARAM_MERCURIO",
    "PARAM_PLOMO",
    "PARAM_ARSENICO",
    "PARAM_ALUMINIO",
    "PARAM_CLORO_RESIDUAL",
    "PARAM_NITRATOS",
    "PARAM_SULFATOS",
    "PARAM_ECOLI",
    "PARAM_COLIFORMES",
    "PARAM_ENTEROCOCOS",
    "PARAM_CIANOBACTERIAS",
    "PARAM_MICROCISTINAS",
]

INDICES_PARAMETROS = {
    nombre: indice
    for indice, nombre in enumerate(PARAMETROS)
}

ESTADOS_GENERALES = {
    0: "DIAGNOSTICO_COMPLETO",
    1: "DIAGNOSTICO_INCOMPLETO",
    2: "DIAGNOSTICO_FUERA_REFERENCIA",
}

CAMPOS_ESPERADOS = [
    "dentro_referencia",
    "fuera_referencia",
    "sin_referencia",
    "no_analizados",
    "no_aplicables",
    "total_evaluados",
]


def compilar_ejecutor(ruta_salida):
    comando = [
        "gcc",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-std=c11",
        *map(str, ARCHIVOS_C),
        "-o",
        str(ruta_salida),
        "-lm",
    ]

    resultado = subprocess.run(
        comando,
        capture_output=True,
        text=True,
    )

    if resultado.returncode != 0:
        raise RuntimeError(
            "Error al compilar el ejecutor:\n"
            + resultado.stderr
        )

    if resultado.stderr.strip():
        print(resultado.stderr)


def validar_caso(caso, archivo):
    campos = [
        "caso",
        "descripcion",
        "resultados",
        "criterios",
        "esperado",
    ]

    for campo in campos:
        if campo not in caso:
            raise ValueError(
                f"Falta el campo '{campo}' en {archivo.name}"
            )

    if not isinstance(caso["resultados"], list):
        raise ValueError("Los resultados deben ser una lista.")

    if not isinstance(caso["criterios"], list):
        raise ValueError("Los criterios deben ser una lista.")

    if len(caso["resultados"]) > len(PARAMETROS):
        raise ValueError("Demasiados resultados registrados.")

    if len(caso["criterios"]) > len(PARAMETROS):
        raise ValueError("Demasiados criterios registrados.")

    if not isinstance(caso["esperado"], dict):
        raise ValueError("El campo esperado debe ser un objeto.")

    resultados_vistos = set()

    for resultado in caso["resultados"]:
        parametro = resultado.get("parametro")

        if parametro not in INDICES_PARAMETROS:
            raise ValueError(
                f"Parámetro desconocido: {parametro}"
            )

        if parametro in resultados_vistos:
            raise ValueError(
                f"Resultado duplicado: {parametro}"
            )

        resultados_vistos.add(parametro)

        estado = resultado.get("estado")

        if estado not in ("ANALIZADO", "NO_APLICA"):
            raise ValueError(
                f"Estado inválido para {parametro}: {estado}"
            )

        if estado == "ANALIZADO":
            valor = resultado.get("valor")
            unidad = resultado.get("unidad")

            if (
                isinstance(valor, bool)
                or not isinstance(valor, (int, float))
                or not math.isfinite(valor)
            ):
                raise ValueError(
                    f"Valor inválido para {parametro}"
                )

            if (
                not isinstance(unidad, str)
                or not unidad
                or len(unidad) > 19
                or any(c.isspace() for c in unidad)
            ):
                raise ValueError(
                    f"Unidad inválida para {parametro}"
                )

    criterios_vistos = set()

    for criterio in caso["criterios"]:
        parametro = criterio.get("parametro")

        if parametro not in INDICES_PARAMETROS:
            raise ValueError(
                f"Criterio con parámetro desconocido: {parametro}"
            )

        if parametro in criterios_vistos:
            raise ValueError(
                f"Criterio duplicado: {parametro}"
            )

        criterios_vistos.add(parametro)

        fuente = criterio.get("fuente")

        if (
            not isinstance(fuente, str)
            or not fuente
            or len(fuente) > 199
            or any(c.isspace() for c in fuente)
        ):
            raise ValueError(
                f"Fuente inválida para {parametro}"
            )

        tiene_minimo = "minimo" in criterio
        tiene_maximo = "maximo" in criterio

        if not tiene_minimo and not tiene_maximo:
            raise ValueError(
                f"El criterio de {parametro} no tiene límites."
            )

        minimo = criterio.get("minimo")
        maximo = criterio.get("maximo")

        for nombre, valor in (
            ("mínimo", minimo),
            ("máximo", maximo),
        ):
            if valor is not None and (
                isinstance(valor, bool)
                or not isinstance(valor, (int, float))
                or not math.isfinite(valor)
            ):
                raise ValueError(
                    f"Límite {nombre} inválido para {parametro}"
                )

        if (
            tiene_minimo
            and tiene_maximo
            and minimo > maximo
        ):
            raise ValueError(
                f"El mínimo supera el máximo para {parametro}"
            )

    for campo in ["estado_general", *CAMPOS_ESPERADOS]:
        if campo not in caso["esperado"]:
            raise ValueError(
                f"Falta el resultado esperado '{campo}'"
            )


def preparar_entrada(caso):
    lineas = []

    resultados = caso["resultados"]
    criterios = caso["criterios"]

    lineas.append(str(len(resultados)))

    for resultado in resultados:
        parametro = INDICES_PARAMETROS[
            resultado["parametro"]
        ]

        estado = (
            0 if resultado["estado"] == "ANALIZADO" else 1
        )

        valor = resultado.get("valor", 0)
        unidad = resultado.get("unidad", "NA")

        lineas.append(
            f"{parametro} {estado} {valor} {unidad}"
        )

    lineas.append(str(len(criterios)))

    for criterio in criterios:
        parametro = INDICES_PARAMETROS[
            criterio["parametro"]
        ]

        tiene_minimo = int("minimo" in criterio)
        minimo = criterio.get("minimo", 0)

        tiene_maximo = int("maximo" in criterio)
        maximo = criterio.get("maximo", 0)

        fuente = criterio["fuente"]

        lineas.append(
            f"{parametro} {tiene_minimo} {minimo} "
            f"{tiene_maximo} {maximo} {fuente}"
        )

    return "\n".join(lineas) + "\n"


def ejecutar_caso(ejecutable, archivo):
    with open(archivo, "r", encoding="utf-8") as entrada:
        caso = json.load(entrada)

    validar_caso(caso, archivo)

    contenido = preparar_entrada(caso)

    with tempfile.NamedTemporaryFile(
        mode="w",
        encoding="utf-8",
        suffix=".txt",
    ) as archivo_temporal:

        archivo_temporal.write(contenido)
        archivo_temporal.flush()

        resultado = subprocess.run(
            [str(ejecutable), archivo_temporal.name],
            capture_output=True,
            text=True,
        )

    if resultado.returncode != 0:
        raise RuntimeError(
            resultado.stderr
            or resultado.stdout
            or "El ejecutor terminó con errores."
        )

    partes = resultado.stdout.strip().split()

    if len(partes) != 8 or partes[0] != "OK":
        raise ValueError(
            f"Respuesta inesperada del ejecutor: {resultado.stdout}"
        )

    valores = list(map(int, partes[1:]))

    estado_general = ESTADOS_GENERALES.get(valores[0])

    if estado_general is None:
        raise ValueError("Estado general desconocido.")

    obtenido = {
        "estado_general": estado_general,
        "dentro_referencia": valores[1],
        "fuera_referencia": valores[2],
        "sin_referencia": valores[3],
        "no_analizados": valores[4],
        "no_aplicables": valores[5],
        "total_evaluados": valores[6],
    }

    return caso, obtenido


def comparar_resultados(esperado, obtenido):
    diferencias = []

    for campo in ["estado_general", *CAMPOS_ESPERADOS]:
        valor_esperado = esperado[campo]
        valor_obtenido = obtenido[campo]

        if valor_esperado != valor_obtenido:
            diferencias.append(
                f"{campo}: esperado={valor_esperado}, "
                f"obtenido={valor_obtenido}"
            )

    return diferencias


def main():
    archivos = sorted(DIRECTORIO_JSON.glob("caso_*.json"))

    if not archivos:
        print("No se encontraron archivos JSON.")
        return 1

    aprobados = 0
    fallidos = 0

    print("=" * 55)
    print("     EVALUACIÓN AUTOMATIZADA DE MUESTRAS DE AGUA")
    print("=" * 55)

    with tempfile.TemporaryDirectory() as temporal:
        ejecutable = Path(temporal) / "ejecutar_pruebas"

        try:
            compilar_ejecutor(ejecutable)
        except RuntimeError as error:
            print(error)
            return 1

        for archivo in archivos:
            try:
                caso, obtenido = ejecutar_caso(
                    ejecutable,
                    archivo,
                )

                diferencias = comparar_resultados(
                    caso["esperado"],
                    obtenido,
                )

                if diferencias:
                    fallidos += 1
                    print(f"\n[ERROR] {archivo.name}")

                    for diferencia in diferencias:
                        print(f"  - {diferencia}")

                else:
                    aprobados += 1
                    print(
                        f"\n[OK] {archivo.name} - "
                        f"{caso['descripcion']}"
                    )

            except Exception as error:
                fallidos += 1
                print(f"\n[ERROR] {archivo.name}")
                print(f"  - {error}")

    total = aprobados + fallidos

    print("\n" + "=" * 55)
    print("                 RESUMEN")
    print("=" * 55)
    print(f"Casos ejecutados: {total}")
    print(f"Aprobados:        {aprobados}")
    print(f"Fallidos:         {fallidos}")

    if fallidos == 0:
        print("\nTodas las pruebas fueron aprobadas.")
        return 0

    print("\nSe encontraron errores en las pruebas.")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
