# Informe Pràctica 5B: Pantalla OLED I2C

**Autors:** Joel Serrano i Ana Jimenez

**Microcontrolador:** ESP32-S3-DevKitC-1

---

## 1. Objectiu de la pràctica

L’objectiu d’aquesta pràctica és aprendre a comunicar una pantalla OLED SSD1306 amb la placa ESP32-S3 utilitzant el protocol I2C.

Per aconseguir-ho, hem desenvolupat un programa capaç de mostrar text i elements gràfics bàsics a la pantalla OLED.

## 2. Desenvolupament de la pràctica

Per realitzar aquesta pràctica hem utilitzat una pantalla OLED SSD1306 connectada al bus I2C de la placa ESP32-S3.

La comunicació amb la pantalla s’ha implementat utilitzant les llibreries `Wire.h`, `Adafruit_GFX.h` i `Adafruit_SSD1306.h`.

El programa inicialitza la pantalla OLED, comprova que la connexió funciona correctament i posteriorment mostra diferents textos i elements gràfics simples a la pantalla.

## 3. Codi principal (`main.cpp`)

El següent codi inicialitza la pantalla OLED SSD1306 i mostra diferents textos i elements gràfics utilitzant el protocol I2C.

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define SDA_PIN 8
#define SCL_PIN 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {

    Serial.println("Error: no es troba la pantalla SSD1306!");

    while (true);
  }

  Serial.println("Pantalla iniciada correctament!");

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 0);
  display.println("Practica 5");

  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("Bus I2C - ESP32-S3");

  display.setCursor(15, 35);
  display.println("Adreca: 0x3C");

  display.drawLine(0, 45, 128, 45, SSD1306_WHITE);

  display.setCursor(25, 50);
  display.println("Connexio OK!");

  display.display();
}

void loop() {

}
```

## 4. Funcionament del codi

Primer inicialitzem la comunicació sèrie i el bus I2C utilitzant la funció `Wire.begin()` amb els pins SDA i SCL definits per a la placa ESP32-S3.

Posteriorment, inicialitzem la pantalla OLED mitjançant la funció `display.begin()`. Si la pantalla no respon correctament, es mostra un missatge d’error pel monitor sèrie i el programa queda aturat.

Quan la pantalla s’inicialitza correctament, es neteja el contingut anterior amb `clearDisplay()` i es configuren diferents paràmetres gràfics com la mida del text, el color i la posició del cursor.

Finalment, es mostren diversos textos informatius i una línia gràfica simple a la pantalla OLED. La funció `display.display()` actualitza la pantalla i mostra el contingut generat.

## 5. Sortida pel monitor sèrie

Quan executem el programa, el monitor sèrie mostra l’estat de la inicialització de la pantalla OLED.

```text
Pantalla iniciada correctament!
```

Una vegada inicialitzada, la pantalla OLED mostra el títol de la pràctica, informació del bus I2C i un missatge indicant que la connexió funciona correctament.

## 6. Diagrama de flux del programa

```mermaid
flowchart TD

    A[Inici programa] --> B[Inicialitzar monitor sèrie]

    B --> C[Inicialitzar comunicació I2C]

    C --> D[Inicialitzar pantalla OLED]

    D --> E{Pantalla detectada?}

    E -- No --> F[Mostrar error]

    F --> G[Aturar programa]

    E -- Sí --> H[Netejar pantalla]

    H --> I[Configurar text i gràfics]

    I --> J[Mostrar contingut OLED]

    J --> K[Fi del setup]
```

## 7. Conclusions

Amb aquesta pràctica hem après a comunicar una pantalla OLED SSD1306 amb la placa ESP32-S3 utilitzant el protocol I2C.

També hem practicat la utilització de llibreries gràfiques per mostrar text i elements visuals simples a la pantalla OLED.

Finalment, aquesta pràctica ens ha ajudat a entendre millor el funcionament dels dispositius de visualització connectats mitjançant el bus I2C.
