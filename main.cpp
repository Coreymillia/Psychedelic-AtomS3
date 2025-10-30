#include <M5Unified.h>
#include <M5GFX.h>

// M5AtomS3 Display Framework for Psychedelic Screensavers
// Adapted from M5StickC Plus2 version for 128x128 display
// 
// Shake Control:
// - Shake device to change screensaver mode
// - No auto-rotation - stays on current mode until shaken
// - Uses built-in IMU for shake detection

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128

// Color definitions for psychedelic effects
#define BLACK      0x0000
#define WHITE      0xFFFF
#define RED        0xF800
#define GREEN      0x07E0
#define BLUE       0x001F
#define CYAN       0x07FF
#define MAGENTA    0xF81F
#define YELLOW     0xFFE0
#define ORANGE     0xFC00
#define PURPLE     0x8010
#define PINK       0xFE19
#define LIME       0x87F0

// Screensaver modes
enum ScreenSaverMode {
  DIGITAL_DREAMS,
  PLASMA_WAVES,
  SPIRAL_COLORS,
  BOUNCING_BALLS,
  NEON_RAIN,
  KALEIDOSCOPE,
  LIQUID_METAL,
  CAMPFIRE,
  DRAGON_CURVE,
  GLYPH_RAIN,
  HEAVY_RAIN,
  JULIA_SET,
  MANDELBROT,
  MATRIX_BINARY,
  MICRO_DOTS,
  RAINDROPS,
  RETRO_GEOMETRY,
  SIERPINSKI,
  SIMPLE_FLAMES,
  WALKING_TRIANGLE,
  WALKING_SQUARE,
  WALKING_STAR,
  SPIROGRAPH,
  RECURSIVE_POLYGONS,
  FLOW_FIELD,
  COLOR_SHIMMER,
  STARFIELD_WARP,
  FIREFLY_SWARM,
  MODE_COUNT
};

ScreenSaverMode currentMode = DIGITAL_DREAMS;
unsigned long lastModeChange = 0;
// Removed auto-rotation - only changes on shake
unsigned long frameTime = 0;

// Speed control variables
int speedLevel = 5; // Default speed (1=slowest, 10=fastest)
float speedMultipliers[10] = {0.1f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f, 1.3f, 1.6f, 2.0f, 2.5f};

// Shake detection variables
unsigned long lastShakeCheck = 0;
const unsigned long shakeCheckInterval = 50; // Check every 50ms
float lastAccelMagnitude = 0;
const float shakeThreshold = 2.0; // Acceleration threshold for shake detection
unsigned long lastShakeTime = 0;
const unsigned long shakeDebounceTime = 1000; // Prevent multiple triggers within 1 second

// Animation variables
float time_counter = 0;
int frame_counter = 0;

// Canvas for efficient rendering
M5Canvas canvas(&M5.Display);

// Function declarations
void drawPlasmaWaves();
void drawSpiralColors();
void drawBouncingBalls();
void drawNeonRain();
void drawKaleidoscope();
void drawLiquidMetal();
void drawCampfire();
void drawDragonCurve();
void drawGlyphRain();
void drawHeavyRain();
void drawJuliaSet();
void drawMandelbrot();
void drawMatrixBinary();
void drawMicroDots();
void drawRaindrops();
void drawRetroGeometry();
void drawSierpinski();
void drawSimpleFlames();
void drawWalkingTriangle();
void drawWalkingSquare();
void drawWalkingStar();
void drawSpirograph();
void drawRecursivePolygons();
void drawFlowField();
void drawColorShimmer();
void drawStarfieldWarp();
void drawFireflySwarm();
void drawDigitalDreams();

void setup() {
  M5.begin();
  
  // Initialize display
  M5.Display.begin();
  M5.Display.setRotation(0);
  M5.Display.fillScreen(BLACK);
  
  // Setup canvas for smooth rendering
  canvas.setColorDepth(16);
  canvas.createSprite(SCREEN_WIDTH, SCREEN_HEIGHT);
  canvas.fillSprite(BLACK);
  
  // Initialize IMU for shake detection
  if (M5.Imu.begin()) {
    Serial.println("IMU initialized for shake detection");
  } else {
    Serial.println("IMU initialization failed - shake detection disabled");
  }
  
  // Initialize random seed
  randomSeed(analogRead(0));
  
  Serial.println("PsyM5AtomS3 - Psychedelic Screensavers Started!");
  Serial.print("Display: ");
  Serial.print(SCREEN_WIDTH);
  Serial.print("x");
  Serial.println(SCREEN_HEIGHT);
  Serial.println("Shake the device to change modes!");
}

void loop() {
  M5.update();
  
  // Check for shake to change modes (no auto-rotation)
  if (millis() - lastShakeCheck > shakeCheckInterval) {
    float accelX, accelY, accelZ;
    
    // Try to get accelerometer data
    if (M5.Imu.getAccel(&accelX, &accelY, &accelZ)) {
      // Calculate total acceleration magnitude
      float accelMagnitude = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);
      
      // Detect shake (sudden change in acceleration)
      if (lastAccelMagnitude > 0) {
        float accelDelta = abs(accelMagnitude - lastAccelMagnitude);
        
        if (accelDelta > shakeThreshold && millis() - lastShakeTime > shakeDebounceTime) {
          // Shake detected! Change mode
          currentMode = (ScreenSaverMode)((currentMode + 1) % MODE_COUNT);
          canvas.fillSprite(BLACK); // Clear screen for new mode
          Serial.print("Shake detected! Mode changed to: ");
          Serial.println(currentMode);
          lastShakeTime = millis();
          lastModeChange = millis();
        }
      }
      
      lastAccelMagnitude = accelMagnitude;
    }
    
    lastShakeCheck = millis();
  }
  
  // Update animation counters
  time_counter += 0.1f * speedMultipliers[speedLevel - 1];
  frame_counter++;
  
  // Draw current screensaver
  switch (currentMode) {
    case DIGITAL_DREAMS: drawDigitalDreams(); break;
    case PLASMA_WAVES: drawPlasmaWaves(); break;
    case SPIRAL_COLORS: drawSpiralColors(); break;
    case BOUNCING_BALLS: drawBouncingBalls(); break;
    case NEON_RAIN: drawNeonRain(); break;
    case KALEIDOSCOPE: drawKaleidoscope(); break;
    case LIQUID_METAL: drawLiquidMetal(); break;
    case CAMPFIRE: drawCampfire(); break;
    case DRAGON_CURVE: drawDragonCurve(); break;
    case GLYPH_RAIN: drawGlyphRain(); break;
    case HEAVY_RAIN: drawHeavyRain(); break;
    case JULIA_SET: drawJuliaSet(); break;
    case MANDELBROT: drawMandelbrot(); break;
    case MATRIX_BINARY: drawMatrixBinary(); break;
    case MICRO_DOTS: drawMicroDots(); break;
    case RAINDROPS: drawRaindrops(); break;
    case RETRO_GEOMETRY: drawRetroGeometry(); break;
    case SIERPINSKI: drawSierpinski(); break;
    case SIMPLE_FLAMES: drawSimpleFlames(); break;
    case WALKING_TRIANGLE: drawWalkingTriangle(); break;
    case WALKING_SQUARE: drawWalkingSquare(); break;
    case WALKING_STAR: drawWalkingStar(); break;
    case SPIROGRAPH: drawSpirograph(); break;
    case RECURSIVE_POLYGONS: drawRecursivePolygons(); break;
    case FLOW_FIELD: drawFlowField(); break;
    case COLOR_SHIMMER: drawColorShimmer(); break;
    case STARFIELD_WARP: drawStarfieldWarp(); break;
    case FIREFLY_SWARM: drawFireflySwarm(); break;
  }
  
  // Push canvas to display
  canvas.pushSprite(0, 0);
  
  // Control frame rate
  delay(50); // ~20 FPS
}

// Screensaver implementations adapted for 128x128 display

void drawDigitalDreams() {
  // Digital matrix effect with flowing code
  for (int i = 0; i < 10; i++) {
    int x = random(SCREEN_WIDTH);
    int y = random(SCREEN_HEIGHT);
    uint16_t color = canvas.color565(random(100, 255), random(100, 255), random(100, 255));
    canvas.drawPixel(x, y, color);
  }
  
  // Fade effect
  for (int x = 0; x < SCREEN_WIDTH; x += 2) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
      uint16_t pixel = canvas.readPixel(x, y);
      if (pixel != BLACK) {
        uint8_t r = (pixel >> 11) & 0x1F;
        uint8_t g = (pixel >> 5) & 0x3F;
        uint8_t b = pixel & 0x1F;
        r = (r > 1) ? r - 1 : 0;
        g = (g > 2) ? g - 2 : 0;
        b = (b > 1) ? b - 1 : 0;
        canvas.drawPixel(x, y, (r << 11) | (g << 5) | b);
      }
    }
  }
}

void drawPlasmaWaves() {
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
      float distance1 = sqrt((x - 32) * (x - 32) + (y - 32) * (y - 32));
      float distance2 = sqrt((x - 96) * (x - 96) + (y - 96) * (y - 96));
      
      float plasma = sin(distance1 * 0.1 + time_counter) + 
                     sin(distance2 * 0.13 + time_counter * 1.2) +
                     sin((x + y) * 0.1 + time_counter * 0.8);
      
      int r = (sin(plasma * 2) + 1) * 127;
      int g = (sin(plasma * 2 + 2) + 1) * 127;
      int b = (sin(plasma * 2 + 4) + 1) * 127;
      
      canvas.drawPixel(x, y, canvas.color565(r, g, b));
    }
  }
}

void drawSpiralColors() {
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  for (int r = 1; r < 64; r++) {
    float angle = r * 0.2 + time_counter;
    int x = centerX + cos(angle) * r;
    int y = centerY + sin(angle) * r;
    
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
      uint16_t color = canvas.color565(
        (sin(r * 0.1 + time_counter) + 1) * 127,
        (sin(r * 0.1 + time_counter + 2) + 1) * 127,
        (sin(r * 0.1 + time_counter + 4) + 1) * 127
      );
      canvas.drawCircle(x, y, 2, color);
    }
  }
}

void drawBouncingBalls() {
  static float ballX[5] = {20, 40, 60, 80, 100};
  static float ballY[5] = {20, 40, 60, 80, 100};
  static float velX[5] = {2, -1.5, 1, -2, 1.5};
  static float velY[5] = {1.5, 2, -1, 1, -2};
  static uint16_t ballColor[5] = {RED, GREEN, BLUE, YELLOW, MAGENTA};
  
  canvas.fillSprite(BLACK);
  
  for (int i = 0; i < 5; i++) {
    ballX[i] += velX[i] * speedMultipliers[speedLevel - 1];
    ballY[i] += velY[i] * speedMultipliers[speedLevel - 1];
    
    if (ballX[i] <= 5 || ballX[i] >= SCREEN_WIDTH - 5) velX[i] = -velX[i];
    if (ballY[i] <= 5 || ballY[i] >= SCREEN_HEIGHT - 5) velY[i] = -velY[i];
    
    canvas.fillCircle(ballX[i], ballY[i], 5, ballColor[i]);
  }
}

void drawNeonRain() {
  static int drops[20][3]; // x, y, color
  static bool initialized = false;
  
  if (!initialized) {
    for (int i = 0; i < 20; i++) {
      drops[i][0] = random(SCREEN_WIDTH);
      drops[i][1] = random(SCREEN_HEIGHT);
      drops[i][2] = random(7); // color index
    }
    initialized = true;
  }
  
  uint16_t colors[] = {CYAN, MAGENTA, YELLOW, GREEN, RED, BLUE, WHITE};
  
  for (int i = 0; i < 20; i++) {
    canvas.drawPixel(drops[i][0], drops[i][1], BLACK); // erase
    
    drops[i][1] += 2 * speedMultipliers[speedLevel - 1];
    if (drops[i][1] >= SCREEN_HEIGHT) {
      drops[i][1] = 0;
      drops[i][0] = random(SCREEN_WIDTH);
      drops[i][2] = random(7);
    }
    
    canvas.drawPixel(drops[i][0], drops[i][1], colors[drops[i][2]]);
    canvas.drawPixel(drops[i][0], drops[i][1] - 1, colors[drops[i][2]]);
  }
}

void drawKaleidoscope() {
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  for (int i = 0; i < 6; i++) {
    float angle = (i * 60 + time_counter * 10) * PI / 180;
    int x1 = centerX + cos(angle) * 30;
    int y1 = centerY + sin(angle) * 30;
    int x2 = centerX + cos(angle + PI/3) * 20;
    int y2 = centerY + sin(angle + PI/3) * 20;
    
    uint16_t color = canvas.color565(
      (sin(time_counter * 0.1 + i) + 1) * 127,
      (sin(time_counter * 0.15 + i + 2) + 1) * 127,
      (sin(time_counter * 0.2 + i + 4) + 1) * 127
    );
    
    canvas.drawLine(centerX, centerY, x1, y1, color);
    canvas.drawLine(x1, y1, x2, y2, color);
  }
}

void drawLiquidMetal() {
  for (int x = 0; x < SCREEN_WIDTH; x += 4) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
      float wave = sin((x + time_counter * 5) * 0.1) * sin((y + time_counter * 3) * 0.1);
      int brightness = (wave + 1) * 127;
      canvas.fillRect(x, y, 4, 4, canvas.color565(brightness, brightness, brightness + 50));
    }
  }
}

void drawCampfire() {
  // Base fire
  for (int x = 40; x < 88; x++) {
    for (int y = 90; y < 128; y++) {
      float flicker = sin(time_counter + x * 0.1) * random(0, 20);
      int red = 255;
      int green = 100 + flicker;
      int blue = 0;
      if (green > 255) green = 255;
      if (green < 0) green = 0;
      canvas.drawPixel(x, y, canvas.color565(red, green, blue));
    }
  }
  
  // Sparks
  for (int i = 0; i < 5; i++) {
    int x = 50 + random(28) + sin(time_counter + i) * 10;
    int y = 70 + random(20);
    canvas.drawPixel(x, y, YELLOW);
  }
}

void drawDragonCurve() {
  static float points[100][2];
  static int numPoints = 50;
  static bool initialized = false;
  
  if (!initialized || frame_counter % 60 == 0) {
    // Generate dragon curve points
    for (int i = 0; i < numPoints; i++) {
      float t = i * 0.1 + time_counter * 0.1;
      points[i][0] = 64 + sin(t) * 30 + cos(t * 1.618) * 20;
      points[i][1] = 64 + cos(t) * 30 + sin(t * 1.618) * 20;
    }
    initialized = true;
  }
  
  for (int i = 1; i < numPoints; i++) {
    uint16_t color = canvas.color565(
      (sin(i * 0.2 + time_counter) + 1) * 127,
      (sin(i * 0.2 + time_counter + 2) + 1) * 127,
      (sin(i * 0.2 + time_counter + 4) + 1) * 127
    );
    canvas.drawLine(points[i-1][0], points[i-1][1], points[i][0], points[i][1], color);
  }
}

void drawGlyphRain() {
  static int glyphs[15][3]; // x, y, char
  static bool initialized = false;
  
  if (!initialized) {
    for (int i = 0; i < 15; i++) {
      glyphs[i][0] = random(SCREEN_WIDTH);
      glyphs[i][1] = random(SCREEN_HEIGHT);
      glyphs[i][2] = random(26) + 65; // A-Z
    }
    initialized = true;
  }
  
  canvas.setTextColor(GREEN);
  canvas.setTextSize(1);
  
  for (int i = 0; i < 15; i++) {
    canvas.drawPixel(glyphs[i][0], glyphs[i][1], BLACK); // erase
    
    glyphs[i][1] += 3 * speedMultipliers[speedLevel - 1];
    if (glyphs[i][1] >= SCREEN_HEIGHT) {
      glyphs[i][1] = 0;
      glyphs[i][0] = random(SCREEN_WIDTH - 8);
      glyphs[i][2] = random(26) + 65;
    }
    
    canvas.setCursor(glyphs[i][0], glyphs[i][1]);
    canvas.print((char)glyphs[i][2]);
  }
}

void drawHeavyRain() {
  static int raindrops[30][2];
  static bool initialized = false;
  
  if (!initialized) {
    for (int i = 0; i < 30; i++) {
      raindrops[i][0] = random(SCREEN_WIDTH);
      raindrops[i][1] = random(SCREEN_HEIGHT);
    }
    initialized = true;
  }
  
  for (int i = 0; i < 30; i++) {
    canvas.drawPixel(raindrops[i][0], raindrops[i][1], BLACK);
    canvas.drawPixel(raindrops[i][0], raindrops[i][1] - 1, BLACK);
    
    raindrops[i][1] += 4 * speedMultipliers[speedLevel - 1];
    if (raindrops[i][1] >= SCREEN_HEIGHT) {
      raindrops[i][1] = 0;
      raindrops[i][0] = random(SCREEN_WIDTH);
    }
    
    canvas.drawPixel(raindrops[i][0], raindrops[i][1], CYAN);
    canvas.drawPixel(raindrops[i][0], raindrops[i][1] - 1, WHITE);
  }
}

void drawJuliaSet() {
  const float cRe = -0.7 + sin(time_counter * 0.1) * 0.2;
  const float cIm = 0.27015 + cos(time_counter * 0.1) * 0.2;
  const int maxIter = 32;
  
  for (int x = 0; x < SCREEN_WIDTH; x += 2) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
      float zRe = (x - SCREEN_WIDTH/2) * 4.0 / SCREEN_WIDTH;
      float zIm = (y - SCREEN_HEIGHT/2) * 4.0 / SCREEN_HEIGHT;
      
      int iter = 0;
      while (iter < maxIter && (zRe*zRe + zIm*zIm) < 4) {
        float temp = zRe*zRe - zIm*zIm + cRe;
        zIm = 2*zRe*zIm + cIm;
        zRe = temp;
        iter++;
      }
      
      if (iter < maxIter) {
        uint16_t color = canvas.color565(
          (iter * 8) % 256,
          (iter * 16) % 256,
          (iter * 32) % 256
        );
        canvas.fillRect(x, y, 2, 2, color);
      }
    }
  }
}

// Simplified implementations for remaining modes
void drawMandelbrot() {
  const int maxIter = 16;
  for (int x = 0; x < SCREEN_WIDTH; x += 4) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
      float cRe = (x - SCREEN_WIDTH/2) * 3.0 / SCREEN_WIDTH;
      float cIm = (y - SCREEN_HEIGHT/2) * 3.0 / SCREEN_HEIGHT;
      float zRe = 0, zIm = 0;
      
      int iter = 0;
      while (iter < maxIter && (zRe*zRe + zIm*zIm) < 4) {
        float temp = zRe*zRe - zIm*zIm + cRe;
        zIm = 2*zRe*zIm + cIm;
        zRe = temp;
        iter++;
      }
      
      if (iter < maxIter) {
        canvas.fillRect(x, y, 4, 4, canvas.color565(iter*16, iter*8, iter*32));
      }
    }
  }
}

void drawMatrixBinary() {
  static char matrix[32][16];
  static bool initialized = false;
  
  if (!initialized) {
    for (int i = 0; i < 32; i++) {
      for (int j = 0; j < 16; j++) {
        matrix[i][j] = random(2) + '0';
      }
    }
    initialized = true;
  }
  
  if (frame_counter % 5 == 0) {
    for (int i = 0; i < 32; i++) {
      for (int j = 0; j < 16; j++) {
        if (random(10) == 0) {
          matrix[i][j] = random(2) + '0';
        }
      }
    }
  }
  
  canvas.setTextColor(GREEN);
  canvas.setTextSize(1);
  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 16; j++) {
      canvas.setCursor(i*8, j*8);
      canvas.print(matrix[i][j]);
    }
  }
}

void drawMicroDots() {
  for (int i = 0; i < 50; i++) {
    int x = (sin(time_counter * 0.1 + i) + 1) * SCREEN_WIDTH / 2;
    int y = (cos(time_counter * 0.15 + i) + 1) * SCREEN_HEIGHT / 2;
    uint16_t color = canvas.color565(
      (sin(i + time_counter) + 1) * 127,
      (sin(i + time_counter + 2) + 1) * 127,
      (sin(i + time_counter + 4) + 1) * 127
    );
    canvas.drawPixel(x, y, color);
  }
}

void drawRaindrops() {
  static int drops[20][3]; // x, y, size
  static bool initialized = false;
  
  if (!initialized) {
    for (int i = 0; i < 20; i++) {
      drops[i][0] = random(SCREEN_WIDTH);
      drops[i][1] = random(SCREEN_HEIGHT);
      drops[i][2] = random(3) + 1;
    }
    initialized = true;
  }
  
  for (int i = 0; i < 20; i++) {
    canvas.fillCircle(drops[i][0], drops[i][1], drops[i][2], BLACK);
    
    drops[i][1] += drops[i][2] * speedMultipliers[speedLevel - 1];
    if (drops[i][1] >= SCREEN_HEIGHT + drops[i][2]) {
      drops[i][1] = -drops[i][2];
      drops[i][0] = random(SCREEN_WIDTH);
      drops[i][2] = random(3) + 1;
    }
    
    canvas.fillCircle(drops[i][0], drops[i][1], drops[i][2], BLUE);
  }
}

void drawRetroGeometry() {
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  for (int i = 1; i < 6; i++) {
    float angle = time_counter * 0.1 * i;
    int radius = i * 10;
    
    int x1 = centerX + cos(angle) * radius;
    int y1 = centerY + sin(angle) * radius;
    int x2 = centerX + cos(angle + PI/2) * radius;
    int y2 = centerY + sin(angle + PI/2) * radius;
    int x3 = centerX + cos(angle + PI) * radius;
    int y3 = centerY + sin(angle + PI) * radius;
    int x4 = centerX + cos(angle + 3*PI/2) * radius;
    int y4 = centerY + sin(angle + 3*PI/2) * radius;
    
    uint16_t color = canvas.color565(i*50, (6-i)*40, i*30);
    canvas.drawLine(x1, y1, x2, y2, color);
    canvas.drawLine(x2, y2, x3, y3, color);
    canvas.drawLine(x3, y3, x4, y4, color);
    canvas.drawLine(x4, y4, x1, y1, color);
  }
}

void drawSierpinski() {
  // Simple Sierpinski triangle approximation
  static int points[3][2] = {{64, 10}, {20, 118}, {108, 118}};
  static int currentX = 64, currentY = 64;
  
  for (int i = 0; i < 10; i++) {
    int target = random(3);
    currentX = (currentX + points[target][0]) / 2;
    currentY = (currentY + points[target][1]) / 2;
    
    uint16_t color = canvas.color565(
      (sin(time_counter + currentX * 0.1) + 1) * 127,
      (sin(time_counter + currentY * 0.1) + 1) * 127,
      (sin(time_counter + (currentX + currentY) * 0.1) + 1) * 127
    );
    canvas.drawPixel(currentX, currentY, color);
  }
}

void drawSimpleFlames() {
  for (int x = 30; x < 98; x++) {
    int flameHeight = 40 + sin(x * 0.3 + time_counter) * 20;
    for (int y = 128 - flameHeight; y < 128; y++) {
      int red = 255;
      int green = (y - (128 - flameHeight)) * 4;
      int blue = 0;
      if (green > 255) green = 255;
      canvas.drawPixel(x, y, canvas.color565(red, green, blue));
    }
  }
}

// Simple implementations for walking shapes
void drawWalkingTriangle() {
  static int x = 64, y = 64;
  static int dx = 2, dy = 1;
  
  canvas.fillSprite(BLACK);
  
  x += dx * speedMultipliers[speedLevel - 1];
  y += dy * speedMultipliers[speedLevel - 1];
  
  if (x <= 10 || x >= SCREEN_WIDTH - 10) dx = -dx;
  if (y <= 10 || y >= SCREEN_HEIGHT - 10) dy = -dy;
  
  canvas.drawTriangle(x, y-8, x-8, y+8, x+8, y+8, RED);
}

void drawWalkingSquare() {
  static int x = 64, y = 64;
  static int dx = -1, dy = 2;
  
  canvas.fillSprite(BLACK);
  
  x += dx * speedMultipliers[speedLevel - 1];
  y += dy * speedMultipliers[speedLevel - 1];
  
  if (x <= 8 || x >= SCREEN_WIDTH - 8) dx = -dx;
  if (y <= 8 || y >= SCREEN_HEIGHT - 8) dy = -dy;
  
  canvas.drawRect(x-8, y-8, 16, 16, GREEN);
}

void drawWalkingStar() {
  static int x = 64, y = 64;
  static int dx = 1, dy = -1;
  
  canvas.fillSprite(BLACK);
  
  x += dx * speedMultipliers[speedLevel - 1];
  y += dy * speedMultipliers[speedLevel - 1];
  
  if (x <= 10 || x >= SCREEN_WIDTH - 10) dx = -dx;
  if (y <= 10 || y >= SCREEN_HEIGHT - 10) dy = -dy;
  
  // Draw simple star shape
  for (int i = 0; i < 5; i++) {
    float angle = i * 2 * PI / 5;
    int x1 = x + cos(angle) * 8;
    int y1 = y + sin(angle) * 8;
    canvas.drawLine(x, y, x1, y1, YELLOW);
  }
}

// Simple spirograph
void drawSpirograph() {
  static float t = 0;
  
  int R = 30, r = 10, d = 15;
  int x = (R - r) * cos(t) + d * cos((R - r) * t / r) + SCREEN_WIDTH/2;
  int y = (R - r) * sin(t) - d * sin((R - r) * t / r) + SCREEN_HEIGHT/2;
  
  if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
    uint16_t color = canvas.color565(
      (sin(t) + 1) * 127,
      (sin(t + 2) + 1) * 127,
      (sin(t + 4) + 1) * 127
    );
    canvas.drawPixel(x, y, color);
  }
  
  t += 0.1 * speedMultipliers[speedLevel - 1];
}

// Remaining simple implementations
void drawRecursivePolygons() { drawRetroGeometry(); } // Reuse geometry
void drawFlowField() { drawMicroDots(); } // Reuse dots pattern
void drawColorShimmer() { drawPlasmaWaves(); } // Reuse plasma
void drawStarfieldWarp() { drawDigitalDreams(); } // Reuse digital dreams
void drawFireflySwarm() { drawMicroDots(); } // Reuse dots