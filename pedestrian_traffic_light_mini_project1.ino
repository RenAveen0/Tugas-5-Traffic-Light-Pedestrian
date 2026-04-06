const int GreenTraffic = 11;
const int YellowTraffic = 10;
const int RedTraffic = 9;
const int PedGreen = 13;
const int PedRed = 12;
const int buttonPin = 2;

volatile bool crossRequest = false;

void setup() {
  pinMode(GreenTraffic, OUTPUT);
  pinMode(YellowTraffic, OUTPUT);
  pinMode(RedTraffic, OUTPUT);
  pinMode(PedGreen, OUTPUT);
  pinMode(PedRed, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(buttonPin), PedWait, FALLING);

  setInitialState();
}

void loop() {
  // MODE NORMAL (loop terus seperti traffic light asli)

  // 1. HIJAU
  digitalWrite(GreenTraffic, HIGH);
  digitalWrite(YellowTraffic, LOW);
  digitalWrite(RedTraffic, LOW);
  delay(5000);

  if (crossRequest) {
    handlePedestrian();
    return;
  }

  // 2. KUNING
  digitalWrite(GreenTraffic, LOW);
  digitalWrite(YellowTraffic, HIGH);
  delay(2000);

  if (crossRequest) {
    handlePedestrian();
    return;
  }

  // 3. MERAH
  digitalWrite(YellowTraffic, LOW);
  digitalWrite(RedTraffic, HIGH);
  delay(6000);

  if (crossRequest) {
    handlePedestrian();
    return;
  }
}

// Interrupt: hanya set flag
void PedWait() {
  crossRequest = true;
}

// Kondisi awal
void setInitialState() {
  digitalWrite(GreenTraffic, HIGH);
  digitalWrite(YellowTraffic, LOW);
  digitalWrite(RedTraffic, LOW);
  digitalWrite(PedGreen, LOW);
  digitalWrite(PedRed, HIGH);
}

// MODE PEDESTRIAN
void handlePedestrian() {
  crossRequest = false;

  // Traffic ke MERAH
  digitalWrite(GreenTraffic, LOW);
  digitalWrite(YellowTraffic, LOW);
  digitalWrite(RedTraffic, HIGH);

  delay(500); // jeda aman

  // Pedestrian HIJAU
  digitalWrite(PedRed, LOW);
  digitalWrite(PedGreen, HIGH);

  delay(5000); // waktu menyebrang

  // Pedestrian kembali MERAH
  digitalWrite(PedGreen, LOW);
  digitalWrite(PedRed, HIGH);

  delay(1000);

  // Kembali ke normal (langsung hijau)
  setInitialState();
}