# Práctica 6.3 – Escritura y Verificación de Datos RFID MIFARE con RC522 y ESP32

## 📖 Descripción general

En esta práctica se ha desarrollado un sistema de escritura y lectura de memoria RFID utilizando una placa ESP32 y un módulo RC522 programados con PlatformIO y el framework Arduino.

El objetivo principal es escribir datos personalizados dentro de una tarjeta RFID MIFARE Classic y posteriormente leer el contenido para verificar que la escritura se ha realizado correctamente.

La práctica amplía los conceptos vistos anteriormente:
- lectura de UID,
- acceso a memoria,
- autenticación,
- y lectura de bloques,

añadiendo ahora:
- escritura de memoria,
- verificación de datos,
- y gestión segura de bloques RFID.

La comunicación entre la ESP32 y el RC522 se realiza mediante el protocolo SPI.

---

# 🎯 Objetivos de la práctica

- Comprender el funcionamiento de escritura RFID.
- Utilizar el lector RC522 con ESP32.
- Autenticarse en bloques MIFARE.
- Escribir datos en memoria RFID.
- Leer datos escritos para verificarlos.
- Utilizar comunicación SPI.
- Mostrar resultados por monitor serie.

---

# 🧠 ¿Qué es una tarjeta MIFARE Classic?

Las tarjetas MIFARE Classic son tarjetas RFID que incluyen:
- memoria interna,
- sectores,
- bloques de datos,
- claves de seguridad,
- y permisos de acceso.

Cada tarjeta puede almacenar:
- texto,
- identificadores,
- datos personalizados,
- configuraciones,
- información de acceso.

---

# 🧠 Organización de memoria MIFARE

La memoria se divide en:
- sectores,
- y bloques.

Cada bloque:
- contiene 16 bytes.

Ejemplo:

| Sector | Bloques |
|---|---|
| Sector 0 | 0,1,2,3 |
| Sector 1 | 4,5,6,7 |

Los últimos bloques de cada sector:
- almacenan claves y permisos,
- y normalmente no deben modificarse.

Por eso en esta práctica se utiliza el bloque 4, considerado seguro para datos de usuario.

---

# 📡 ¿Por qué se usa SPI?

El RC522 utiliza SPI porque:
- requiere comunicación rápida,
- transmisión estable,
- y soporte full-duplex.

SPI es ideal para:
- lectores RFID,
- memorias,
- pantallas,
- módulos de alta velocidad.

---

# 🔌 Pines SPI utilizados

| Señal SPI | GPIO ESP32 |
|---|---|
| SCK | GPIO18 |
| MISO | GPIO19 |
| MOSI | GPIO23 |
| SS / SDA | GPIO5 |
| RST | GPIO22 |

---

# 🔌 Materiales utilizados

| Componente | Función |
|---|---|
| ESP32 DevKit V1 | Microcontrolador principal |
| RC522 | Lector RFID |
| Tarjeta MIFARE Classic | Memoria RFID |
| Cable USB | Alimentación y programación |
| Cables jumper | Conexiones |
| Protoboard | Montaje |

---

# 🔗 Conexiones físicas

| RC522 | ESP32 |
|---|---|
| SDA / SS | GPIO5 |
| SCK | GPIO18 |
| MOSI | GPIO23 |
| MISO | GPIO19 |
| RST | GPIO22 |
| GND | GND |
| 3.3V | 3V3 |

⚠️ Importante:
- El RC522 funciona exclusivamente a 3.3 V.
- Nunca debe alimentarse con 5 V.

---

# ⚙️ Funcionamiento del código

---

# 📚 Librerías utilizadas

```cpp
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
```

---

## Función de cada librería

| Librería | Función |
|---|---|
| Arduino.h | Funciones básicas |
| SPI.h | Comunicación SPI |
| MFRC522.h | Control del RC522 |

---

# 🧩 Configuración de pines

```cpp
#define SS_PIN   5
#define RST_PIN  22
```

Define:
- selección SPI,
- reset del lector.

---

# 🧩 Creación del objeto RFID

```cpp
MFRC522 rfid(SS_PIN, RST_PIN);
```

Este objeto controla:
- el lector,
- la autenticación,
- lectura,
- y escritura RFID.

---

# ⚙️ Configuración inicial (setup)

---

## Inicialización serie

```cpp
Serial.begin(115200);
```

Permite mostrar:
- UID,
- estado,
- errores,
- datos escritos.

---

## Inicialización SPI

```cpp
SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
```

Configura el bus SPI.

---

## Inicialización RC522

```cpp
rfid.PCD_Init();
```

Inicializa el lector RFID.

---

# 🔄 Funcionamiento del loop()

El programa:
1. espera una tarjeta,
2. detecta el UID,
3. autentica el bloque,
4. escribe datos,
5. vuelve a leer el bloque,
6. verifica la escritura.

---

# 🪪 Detección de tarjeta

```cpp
rfid.PICC_IsNewCardPresent()
```

Detecta si una nueva tarjeta está presente.

---

# 📖 Lectura del UID

```cpp
rfid.PICC_ReadCardSerial()
```

Lee el identificador único de la tarjeta.

---

# 🔐 Clave de autenticación

```cpp
MFRC522::MIFARE_Key key;
```

Se utiliza la clave por defecto:

```text
FF FF FF FF FF FF
```

---

# 🧠 ¿Por qué se necesita autenticación?

Las tarjetas MIFARE protegen cada sector mediante claves.

Sin autenticación:
- no se puede escribir memoria.

---

# 📦 Bloque utilizado

```cpp
byte block = 4;
```

Se utiliza el bloque 4 porque:
- pertenece a datos de usuario,
- y evita modificar bloques de control.

---

# ✍️ Datos a escribir

```cpp
byte dataBlock[16]
```

Contiene el texto:

```text
HUGO EDGAR
```

Cada bloque admite:
- máximo 16 bytes.

---

# 🔐 Autenticación del bloque

```cpp
rfid.PCD_Authenticate(...)
```

Antes de escribir:
- la ESP32 debe autenticarse correctamente.

---

# ✍️ Escritura del bloque

```cpp
rfid.MIFARE_Write(block, dataBlock, 16);
```

Escribe:
- los 16 bytes en memoria RFID.

---

# ✅ Escritura correcta

Si todo funciona:

```text
✅ Datos escritos correctamente
```

---

# 📖 Verificación de escritura

Tras escribir:
- el programa vuelve a leer el bloque.

```cpp
rfid.MIFARE_Read(...)
```

Esto permite comprobar que:
- los datos se han almacenado correctamente.

---

# 🖨️ Mostrar contenido leído

Ejemplo:

```text
Contenido leido: HUGO EDGAR
```

---

# 🛑 Finalizar comunicación

```cpp
rfid.PICC_HaltA();
rfid.PCD_StopCrypto1();
```

Finaliza la sesión actual y libera el lector.

---

# ⏱️ Retardo final

```cpp
delay(3000);
```

Evita múltiples escrituras repetidas.

---

# 🚀 Guía de uso

## 1. Conectar el RC522

Realizar las conexiones indicadas anteriormente.

---

## 2. Instalar librerías

En PlatformIO:

```ini
lib_deps =
  miguelbalboa/MFRC522
```

---

## 3. Compilar y subir el código

Abrir el proyecto en:
- Visual Studio Code
- PlatformIO

Compilar y cargar el programa.

---

## 4. Abrir monitor serie

Configurar:

```ini
monitor_speed = 115200
```

---

## 5. Acercar tarjeta RFID

Aproximar:
- una tarjeta MIFARE,
- o un llavero compatible.

---

## 6. Ver escritura y lectura

El monitor serie mostrará:
- UID,
- escritura correcta,
- contenido leído.

---

# ✅ Resultado esperado

Ejemplo:

```text
--- TARJETA DETECTADA ---
UID: 04 A3 F2 8B

✅ Datos escritos correctamente
Contenido leido: HUGO EDGAR
```

---

# ⚠️ Posibles errores

## Error autenticando

Puede deberse a:
- clave incorrecta,
- tarjeta protegida,
- sector bloqueado.

---

## Error escribiendo

Puede deberse a:
- fallo de comunicación,
- alimentación incorrecta,
- tarjeta incompatible.

---

## El contenido no coincide

Puede deberse a:
- escritura incompleta,
- mala lectura,
- corrupción de datos.

---

# 📚 Conceptos aprendidos

Durante esta práctica se han trabajado:
- RFID.
- MIFARE Classic.
- Comunicación SPI.
- Escritura de memoria.
- Lectura de verificación.
- Autenticación RFID.
- Gestión de bloques.
- Seguridad RFID.

---

# 🌍 Aplicaciones reales

Este tipo de sistemas se utiliza en:
- control de acceso,
- tarjetas de usuario,
- identificación personalizada,
- almacenamiento RFID,
- automatización industrial,
- domótica.

---

# 🏁 Conclusión

La práctica demuestra cómo utilizar una ESP32 y un lector RC522 para escribir y verificar datos dentro de una tarjeta RFID MIFARE mediante autenticación y acceso seguro a memoria. Este tipo de sistemas permite implementar soluciones avanzadas de identificación y almacenamiento RFID.