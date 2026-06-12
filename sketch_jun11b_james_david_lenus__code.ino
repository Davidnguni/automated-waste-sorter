// Pin Definitions
const int metalButton = 2;   
const int plasticButton = 7;  
const int redLED = 4;        
const int greenLED = 8;      
const int conveyorMotor = 12; 

// Sorting Gate DC Motor Terminals
const int gatePinA = 9;  // Connected to Terminal 1     
const int gatePinB = 3;  // Connected to Terminal 2     

void setup() {
  pinMode(metalButton, INPUT);
  pinMode(plasticButton, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(conveyorMotor, OUTPUT);
  pinMode(gatePinA, OUTPUT);
  pinMode(gatePinB, OUTPUT);
  
  // Start the conveyor belt immediately
  digitalWrite(conveyorMotor, HIGH);
  
  // Keep sorting motor completely stopped at start
  digitalWrite(gatePinA, LOW);
  digitalWrite(gatePinB, LOW);
}

void loop() {
  
  // 1. METALLIC WASTE DETECTED (Turn Left 45 degrees, then back)
  if (digitalRead(metalButton) == HIGH) {
    digitalWrite(redLED, HIGH);       
    
    // SPIN CLOCKWISE (LEFT)
    digitalWrite(gatePinA, HIGH); // 5V
    digitalWrite(gatePinB, LOW);  // 0V
    delay(300); // Adjust this time so it stops at roughly 45 degrees
    
    // HOLD POSITION
    digitalWrite(gatePinA, LOW);
    digitalWrite(gatePinB, LOW);
    delay(1500); // Wait for waste to fall into the bin
    
    // RETURN TO CENTER (SPIN COUNTER-CLOCKWISE)
    digitalWrite(gatePinA, LOW);  // 0V
    digitalWrite(gatePinB, HIGH); // 5V
    delay(300); 
    
    // STOP AT CENTER
    digitalWrite(gatePinA, LOW);
    digitalWrite(gatePinB, LOW);
    
    digitalWrite(redLED, LOW);        
  }
  
  // 2. PLASTIC WASTE DETECTED (Turn Right 135 degrees, then back)
  else if (digitalRead(plasticButton) == HIGH) {
    digitalWrite(greenLED, HIGH);     
    
    // SPIN COUNTER-CLOCKWISE (RIGHT)
    digitalWrite(gatePinA, LOW);  // 0V
    digitalWrite(gatePinB, HIGH); // 5V
    delay(300); // Adjust this time so it stops at roughly 135 degrees
    
    // HOLD POSITION
    digitalWrite(gatePinA, LOW);
    digitalWrite(gatePinB, LOW);
    delay(1500); // Wait for waste to fall into the bin
    
    // RETURN TO CENTER (SPIN CLOCKWISE)
    digitalWrite(gatePinA, HIGH); // 5V
    digitalWrite(gatePinB, LOW);  // 0V
    delay(300);
    
    // STOP AT CENTER
    digitalWrite(gatePinA, LOW);
    digitalWrite(gatePinB, LOW);
    
    digitalWrite(greenLED, LOW);      
  }
  
  // Ensure conveyor stays on
  digitalWrite(conveyorMotor, HIGH);
}