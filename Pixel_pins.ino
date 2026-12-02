#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <math.h>

Adafruit_ST7789 pantalla(D3, D2, D1);
GFXcanvas16 cuadro(240, 135);

const uint16_t BLANCO = 0xFFFF;
const uint16_t NEGRO = 0x0000;
const uint16_t ROSA = 0xFBB6;

uint16_t mezclar(
  int r1, int g1, int b1,
  int r2, int g2, int b2,
  float cantidad
) {
  int r = r1 + (r2 - r1) * cantidad;
  int g = g1 + (g2 - g1) * cantidad;
  int b = b1 + (b2 - b1) * cantidad;

  return pantalla.color565(r, g, b);
}

void dibujarConejo(int x, int y) {
  // Cola
  cuadro.fillCircle(x - 25, y - 14, 8, BLANCO);

  // Cuerpo blanco y manchas negras
  cuadro.fillRoundRect(x - 24, y - 28, 43, 29, 13, BLANCO);
  cuadro.fillCircle(x - 12, y - 19, 7, NEGRO);
  cuadro.fillCircle(x + 1, y - 11, 5, NEGRO);

  // Patas
  cuadro.fillRoundRect(x - 17, y - 5, 18, 8, 4, BLANCO);
  cuadro.fillRoundRect(x + 8, y - 5, 16, 8, 4, BLANCO);

  // Orejas
  cuadro.fillRoundRect(x + 2, y - 66, 10, 35, 5, BLANCO);
  cuadro.fillRoundRect(x + 17, y - 62, 10, 32, 5, BLANCO);

  cuadro.fillRoundRect(x + 5, y - 62, 4, 23, 2, ROSA);
  cuadro.fillRoundRect(x + 20, y - 58, 4, 21, 2, ROSA);

  // Punta negra de una oreja
  cuadro.fillRoundRect(x + 2, y - 66, 10, 9, 4, NEGRO);

  // Cabeza
  cuadro.fillCircle(x + 14, y - 28, 19, BLANCO);

  // Mancha junto al ojo
  cuadro.fillCircle(x + 22, y - 32, 7, NEGRO);
  cuadro.fillCircle(x + 24, y - 33, 2, BLANCO);

  // Mejilla y nariz
  cuadro.fillCircle(x + 24, y - 22, 3, ROSA);
  cuadro.fillTriangle(
    x + 30, y - 27,
    x + 34, y - 25,
    x + 30, y - 23,
    ROSA
  );
}

void dibujarNube(int x, int y, uint16_t color) {
  cuadro.fillCircle(x, y, 9, color);
  cuadro.fillCircle(x + 12, y - 5, 12, color);
  cuadro.fillCircle(x + 25, y, 9, color);
}

void setup() {
  pinMode(D0, OUTPUT);
  digitalWrite(D0, LOW);

  SPI.begin(D8, -1, D10, D3);

  pantalla.init(135, 240);
  pantalla.setRotation(1);
  pantalla.setSPISpeed(10000000);
  pantalla.fillScreen(NEGRO);

  digitalWrite(D0, HIGH);
}

void loop() {
  uint32_t ahora = millis();

  // Ciclo de 20 segundos:
  // dia, atardecer, noche y amanecer.
  float tiempo = (ahora % 20000UL) / 1000.0f;
  float noche;

  if (tiempo < 7) {
    noche = 0;
  } else if (tiempo < 10) {
    noche = (tiempo - 7) / 3;
  } else if (tiempo < 17) {
    noche = 1;
  } else {
    noche = 1 - (tiempo - 17) / 3;
  }

  uint16_t cielo = mezclar(
    150, 215, 255,
    12, 18, 50,
    noche
  );

  uint16_t pasto = mezclar(
    125, 195, 90,
    30, 70, 50,
    noche
  );

  uint16_t sombra = mezclar(
    85, 145, 65,
    15, 40, 30,
    noche
  );

  cuadro.fillScreen(cielo);

  // Estrellas que aparecen al anochecer
  if (noche > 0.35f) {
    float brillo = (noche - 0.35f) / 0.65f;

    uint16_t estrella = mezclar(
      12, 18, 50,
      255, 255, 225,
      brillo
    );

    const int posiciones[][2] = {
      {15, 16}, {48, 43}, {78, 12},
      {108, 25}, {147, 14}, {170, 47},
      {218, 17}, {227, 61}
    };

    for (int i = 0; i < 8; i++) {
      int x = posiciones[i][0];
      int y = posiciones[i][1];

      cuadro.drawPixel(x, y, estrella);

      if ((ahora / 600 + i) % 3 == 0) {
        cuadro.drawFastHLine(x - 1, y, 3, estrella);
        cuadro.drawFastVLine(x, y - 1, 3, estrella);
      }
    }
  }

  // Sol durante el dia
  if (noche < 0.6f) {
    int ySol = 25 + (int)(noche * 145);

    cuadro.fillCircle(
      198, ySol, 13,
      pantalla.color565(255, 220, 80)
    );
  }

  // Luna durante la noche
  if (noche > 0.4f) {
    int yLuna = 25 + (int)((1 - noche) * 145);

    cuadro.fillCircle(
      198, yLuna, 13,
      pantalla.color565(245, 245, 215)
    );

    cuadro.fillCircle(204, yLuna - 5, 11, cielo);
  }

  uint16_t nube = mezclar(
    255, 255, 255,
    45, 50, 80,
    noche
  );

  dibujarNube(25, 30, nube);

  // Suelo y pasto en movimiento
  int suelo = 108;
  cuadro.fillRect(0, suelo + 3, 240, 24, pasto);

  int desplazamiento = (ahora / 25) % 24;

  for (int x = -24; x < 264; x += 24) {
    int posicion = x - desplazamiento;

    cuadro.drawLine(
      posicion, 125,
      posicion + 3, 119,
      sombra
    );

    cuadro.drawLine(
      posicion + 3, 125,
      posicion + 6, 121,
      sombra
    );
  }

  // Salto del conejo
  float fase = (ahora % 1000UL) / 1000.0f;
  int salto = (int)(32 * sinf(fase * PI));
  int anchoSombra = 40 - salto / 2;

  cuadro.fillRoundRect(
    118 - anchoSombra / 2,
    suelo + 3,
    anchoSombra,
    5,
    2,
    sombra
  );

  dibujarConejo(115, suelo - salto);

  pantalla.drawRGBBitmap(
    0, 0,
    cuadro.getBuffer(),
    240, 135
  );

  delay(15);
}