/*
 * based on https://dronebotworkshop.com/dc-volt-current/
 * voltmeter-ammeter dual for simetrical power supply
 * original dsign by Nicu FLORICA (niq_ro)
 * v.1 - initial version (info in serial, resistive dividers and ACS712 sensors)
 * 
  */

#define Pintens1 A0 // resistive divider for negative leg:  GND..R11..Pintensiune1...R12..V-
#define Pincurent1 A1   // ACS712 sensor for negative leg 
#define Pintens2 A2 // resistive divider for positive and negative leg: V+..R21..Pintensiune1...R22..V-
#define Pincurent2 A3   // ACS712 sensor for positive leg


// Variables for ACS712 sensors: measured Voltage and Calculated Current
double Vacs1 = 0;
double Current1 = 0;
double Vacs2 = 0;
double Current2 = 0;

// Constants for Scale Factor
// Use one that matches your version of ACS712
 
//const double scale_factor = 0.185; // 5A
//const double scale_factor = 0.1; // 20A
const double scale_factor = 0.066; // 30A
 
// Constants for A/D converter resolution
// Arduino has 10-bit ADC, so 1024 possible values
// Reference voltage is 5V if not using AREF external reference
// Zero point is half of Reference Voltage
 
const double vRef = 5.00;
const double resConvert = 1024;
double resADC = vRef/resConvert;
double zeroPoint = vRef/2;
 
// Floats for ADC voltage & Input voltage
float Vneg;
float Vtot;
float Vpos; 
 
// Floats for resistor values in divider (in ohms)
float R11 = 47000.0;  // GND..R11..Pintensiune1...R12..V-
float R12 = 4700.0; 
float R21 = 100000.0; // V+..R21..Pintensiune1...R22..V-
float R22 = 4700.0; 

// Floates for power consumptions
float Pneg = 0.;
float Ppos = 0.;
float Ptot = 0.;


void setup() {
  Serial.begin(9600);
  Serial.println(" ");
  Serial.println("Dual Volt and Am-meter for dual-rail power supply");
}

void loop() {

/*
  Vneg = 0.;
  Vtot = 0.';
  Vpos = 0.;

  Vacs1 = 0.;
  Vacs2 = 0.;
*/

 // Voltage dividers and sensors is read 1000 Times for precision
  for(int i = 0; i < 100; i++) 
  {
    Vneg  = Vneg  + (resADC * analogRead(Pintens1)/(R12/(R11+R12)));
    delay(1); 
    Vtot  = Vtot  + (resADC * analogRead(Pintens2)/(R22/(R21+R22)));
    delay(1); 
    Vacs1 = Vacs1 + (resADC * analogRead(Pincurent1));   
    delay(1);
    Vacs2 = Vacs2 + (resADC * analogRead(Pincurent2)); 
    delay(1); 
  }
  
  // Get voltges:
  Vneg  = Vneg  /100.;
  Vtot  = Vtot  /100.;
  Vpos  = Vtot - Vneg;

  Vacs1 = Vacs1 /100.;
  Vacs2 = Vacs2 /100.;

  
  // Convert Vout into Current using Scale Factor
  Current1 = (Vacs1 - zeroPoint)/ scale_factor;                   
  Current2 = (Vacs2 - zeroPoint)/ scale_factor;  

  // Convert Vout/Iout into Power
  Pneg = Vneg * Current1;
  Ppos = Vpos * Current2;
  Ptot = Pneg + Ppos;
 
  // Print Vout and Current to tthe Current = ");                  
  Serial.print("ACS712 Sensor1: Vacs1 = ");           
  Serial.print(Vacs1,2); 
  Serial.print(" Volts");                            
  Serial.print("\t Current1 = ");                  
  Serial.print(Current1,2);
  Serial.println(" Amps");                             

  // Print Vout and Current to the Current = ");                  
  Serial.print("ACS712 Sensor2: Vacs2 = ");           
  Serial.print(Vacs2,2); 
  Serial.print(" Volts");                            
  Serial.print("\t Current2 = ");                  
  Serial.print(Current2,2);
  Serial.println(" Amps");   


   // Print results to Serial Monitor to 2 decimal places
  Serial.print("Total Voltage = ");
  Serial.println(Vtot, 2);
  Serial.print("Negative Voltage = ");
  Serial.println(Vneg, 2);
  Serial.print("Positive Voltage = ");
  Serial.println(Vpos, 2);

   // Print results to Serial Monitor to 2 decimal places
  Serial.print("Total Power = ");
  Serial.println(Ptot, 2);
  Serial.print("Negative Power = ");
  Serial.println(Pneg, 2);
  Serial.print("Positive Power = ");
  Serial.println(Ppos, 2);


  delay(1000); 
}  // end main loop
