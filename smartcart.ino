#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Item-price map
struct Item {
  const char* name;
  int price;
};

Item items[] = {
  {"banana", 10},
  {"carrot", 5},
  {"orange", 7},
  {"red cup", 12},
  {"toiletpapier", 15}
};

int total = 0;
bool itemScanned = false;

int getPrice(String itemName) {
  for (Item item : items) {
    if (itemName.equalsIgnoreCase(item.name)) {
      return item.price;
    }
  }
  return 0;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);  // SDA, SCL

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Cart Ready");
}

void loop() {
  if (Serial.available()) {
    String item = Serial.readStringUntil('\n');
    item.trim();

    int price = getPrice(item);
    total += price;

    // Clear Smart Cart message once item is scanned
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(item);
    lcd.setCursor(0, 1);
    lcd.print("Rs:");
    lcd.print(price);
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Total: Rs.");
    lcd.print(total);
    delay(2000);

    // After showing total, wait for next item
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Smart Cart Ready");
  }
}