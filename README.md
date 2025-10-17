# Trabajo Práctico Número 2: Testing unitario

## Relación con el Proyecto Final

El código desarrollado en este trabajo práctico corresponde a un **driver de manejo de entradas y salidas digitales**, acompañado por su **suite de pruebas unitarias**.
Este módulo constituye una parte fundamental dentro del firmware de la **estación remota** del *Sistema modular para monitoreo y control industrial con comunicación inalámbrica y capacidades de automatización embebida*.

En este contexto, el driver permite:
- Inicializar y controlar las salidas digitales, garantizando su correcto estado.
- Leer el valor lógico de las entradas digitales industriales.
- Validar condiciones fuera de rango y notificar errores.
- Disponer de una API simple y confiable que servirá de base para la integración con el resto del firmware de la estación remota.

## Uso del repositorio

Este repositorio utiliza \[pre-commit] (https: //pre-commit.com) para validaciones de formato. Para trabajar con el mismo usted debería tener instalado:

1. pre-commit (https://pre-commit.com/#install)

Después de clonar el repositorio usted debería ejecutar el siguiente comando:
...
pre-commit install
...

Para generar la documentación del proyecto se utiliza el siguiente comando:
...
make doc
...

Para "compilar" el proyecto se utiliza el siguiente comando:
...
make all
...

## License

This work is distributed under the terms of the \[MIT] (https://spdx.org/licenses/MIT.html) license.
