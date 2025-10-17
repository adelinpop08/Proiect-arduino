// Joc de reflex - STM32F401 Nucleo-64
// LED: PA5
// Buton: PC13 B1 FIZIC


const int ledPin = PA5;
const int buttonPin = PC13;

unsigned long startTime = 0;
unsigned long reactionTime = 0;
bool waiting = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(115200);

  Serial.println("=== Joc de reflex  ===");
  Serial.println("Apasa butonul cand se aprinde LED-ul!");
  delay(2000);
}

void loop() {
  // LED stins - pregatim o noua runda
  digitalWrite(ledPin, LOW);
  Serial.println("Pregateste-te...");

  // Asteptam un timp aleator (1–5 secunde)
  int waitTime = random(1000, 5000);
  delay(waitTime);

  // Pornim LED-ul
  digitalWrite(ledPin, HIGH);
  startTime = millis();
  waiting = true;

  // Asteptam apasarea butonului
  while (waiting) {
    if (digitalRead(buttonPin) == LOW) {
      reactionTime = millis() - startTime;
      waiting = false;
    }
  }

  // Oprim LED-ul si afisam rezultatul
  digitalWrite(ledPin, LOW);
  Serial.print("Timp de reactie: ");
  Serial.print(reactionTime);
  Serial.println(" ms");

  Serial.println("Urmatoarea runda in 3 secunde...");
  delay(3000);
}
