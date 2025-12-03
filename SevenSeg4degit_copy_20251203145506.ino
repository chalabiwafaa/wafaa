
int segA = 2;
int segB = 3;
int segC = 4;
int segD = 5;
int segE = 6;
int segF = 7;
int segG = 8;
int segDP = 9; 

int dig1 = 10;
int dig2 = 11;
int dig3 = 12;
int dig4 = 13;


#define TRIG A0
#define ECHO A1
#define BUTTON 1
#define boutton 2 
long duration;
float distance;
float baseline =20;



byte chiffres[10][7] = {
  {1,1,1,1,1,1,0}, //0
  {0,1,1,0,0,0,0}, //1
  {1,1,0,1,1,0,1}, //2
  {1,1,1,1,0,0,1}, //3
  {0,1,1,0,0,1,1}, //4
  {1,0,1,1,0,1,1}, //5
  {1,0,1,1,1,1,1}, //6
  {1,1,1,0,0,0,0}, //7
  {1,1,1,1,1,1,1}, //8
  {1,1,1,1,0,1,1}  //9
};

bool HauteurFixeeActive = false;
long HauteurFixee = 0;
bool lastButtonState = HIGH;






void setup() {
  
  for(int i=2;i<=9;i++) pinMode(i, OUTPUT);
 
  for(int i=10;i<=13;i++) pinMode(i, OUTPUT);
  
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  Serial.begin(9600);

}


void afficherChiffre(int digitPin, int chiffre, bool allumerDP = false) {
  digitalWrite(digitPin, LOW);
  digitalWrite(segA, chiffres[chiffre][0]);
  digitalWrite(segB, chiffres[chiffre][1]);
  digitalWrite(segC, chiffres[chiffre][2]);
  digitalWrite(segD, chiffres[chiffre][3]);
  digitalWrite(segE, chiffres[chiffre][4]);
  digitalWrite(segF, chiffres[chiffre][5]);
  digitalWrite(segG, chiffres[chiffre][6]);
  digitalWrite(segDP, allumerDP ? HIGH : LOW);
  delay(5);
  digitalWrite(digitPin, HIGH); 
}


void afficherNombre(int nombre, int dpDigit = -1) { 
  int d1 = nombre / 1000;
  int d2 = (nombre / 100) % 10;
  int d3 = (nombre / 10) % 10;
  int d4 = nombre % 10;

  afficherChiffre(dig1, d1, dpDigit == 1);
  afficherChiffre(dig2, d2, dpDigit == 2);
  afficherChiffre(dig3, d3, dpDigit == 3);
  afficherChiffre(dig4, d4, dpDigit == 4);
}



long lireHauteur() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  long distance = duration * 0.034 / 2; // en cm
  return distance;
}

void loop(){
 
   float Hauteur = baseline - distance;
    
  

  bool buttonState = digitalRead(BUTTON);

  // Détection appui 
  if (lastButtonState == HIGH && buttonState == LOW) {

    if (!HauteurFixeeActive) {
      HauteurFixee = lireHauteur();
      if (HauteurFixee > 20) HauteurFixee = 20;
      HauteurFixeeActive = true;
      Serial.print("hauteur: ");
      Serial.println(HauteurFixee);
    } 
    else {
      HauteurFixeeActive = false;
      Serial.println("hauteur non fixée:");
    }

    delay(80); 
  }

  lastButtonState = buttonState;

  long distance;

  if (HauteurFixeeActive) Hauteur = HauteurFixee;
  else {
    Hauteur = lireHauteur();
    if (Hauteur > 20) Hauteur = 20;
  }

  afficherNombre(Hauteur, 2);  
   }







   
