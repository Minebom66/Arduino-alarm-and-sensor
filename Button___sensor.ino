
//Code lock
int code[] = {1, 3, 2, 1, 3, 2};
int inpcode[6];
int inpIndex = 0;

const int reset = 5;
const int button1 = 2;
const int button2 = 3;
const int button3 = 4;

//for sensorn
int lampstate = 0;
String serinp;
const int trigPin = 9;  
const int echoPin = 10; 
const int speak = 8;
float duration, distance;

int alarm = 0;


//Checks if the inputed arrays have the same numbers
//returns 1 if not returns 0 if they are
int equal(int arr1[], int arr2[]){
  for (byte i = 0; i < 6; i = i + 1) {
      if (not(arr1[i] == arr2[i])){
        return 1;
      }
      
    }
   return 0;
}

//main function for th sensor
void sound(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
  Serial.print("Distance: ");
  Serial.println(distance);
}

//not really in use
void lamp() {
  Serial.println("just ran the function");
  if (lampstate == 1){
    digitalWrite(A0, LOW);
  }
  else{
    digitalWrite(A0, HIGH);
  }
}



void setup() {
  pinMode(A0, OUTPUT);
  digitalWrite(A0, HIGH);
  //For ultra sound thing
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("start");
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  //reset
  pinMode(reset, INPUT_PULLUP);
//reset array to fix problems at start
  for (int i = 0; i < 6; i++) {
  inpcode[i] = 0;

  pinMode(7, OUTPUT); //Armed light
  }
  

  
}

void loop() {
  //ultra sound sensor
 lampstate = digitalRead(A0);
  //lamp();
  sound();

  //serinp = Serial.readString();
  //Serial.print("INPUT: ");
  //Serial.println(serinp);
  
  //if detection
  if (distance < 50){
 lampstate = digitalRead(A0);
  //lamp();
  sound();
    Serial.println("Detection!!!");
    
    if (equal(code, inpcode)== 1){
   //   Serial.println("Equal---------");
      tone(speak, 200);

    }
    
    
    digitalWrite(A0, HIGH);
   
  }
  else{
    //noTone(speak);
    digitalWrite(A0, LOW);
    
  }
  
  
  // Button 1
    if (digitalRead(button1) == 0){
    Serial.println("Button 1 ON: ");
    Serial.println("---");
    
    if (inpIndex < 6) {         
     inpcode[inpIndex] = 1;
     inpIndex++;
    }  
     
    while (digitalRead(button1) == 0){
      Serial.println("waiting for relese of button 1");
      }
    }

    //Button 2
    if (digitalRead(button2) == 0){
    Serial.println("Button 2 ON ");
    Serial.println("---");
    if (inpIndex < 6) {         
     inpcode[inpIndex] = 2;
     inpIndex++;
    } 
    while (digitalRead(button2) == 0){
      Serial.println("waiting for relese of button 2");
      }
    }
    
 //Button 3
    if (digitalRead(button3) == 0){
    Serial.println("Button 3 ON ");
    Serial.println("---");
    if (inpIndex < 6) {         
     inpcode[inpIndex] = 3;
     inpIndex++;
    } 
    while (digitalRead(button3) == 0){
      Serial.println("waiting for relese of button 3");
      }
    }



    
    if (digitalRead(button1) == 1 && digitalRead(button2) == 1 && digitalRead(button3) == 1){
      //Serial.println("no input");
    }


    for (byte i = 0; i < 6; i = i + 1) {
      Serial.println(inpcode[i]);
      
    }
    Serial.println("_________________");


    //Reset 
    if (digitalRead(reset) == 0){
      Serial.println("Reseting...");
      for (byte i = 0; i < 6; i = i + 1) {
      inpcode[i] = 0;
      inpIndex = 0;
      
      
    }
      }

    
    if (equal(code, inpcode)== 0){
      Serial.println("Equal---------");
      noTone(speak);
      digitalWrite(7, LOW); //armed light
    }
    else{
      digitalWrite(7, HIGH);
    }

    
    
}
