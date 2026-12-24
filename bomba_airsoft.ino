#include <LiquidCrystal.h> //libreria LCD
#include <Keypad.h> //libreria Teclado
#include <SoftwareSerial.h>

// Constantes
const int Buzzer=7;
const int Relay=6;

// Temporizador
int cuentaSeg = 00;
int cuentaMin = 00;
int intento = 0;
int tamanoAct = 0;
int actBomba = 0;
char MMin[1];
char SSeg[1];
int intervalo=1000;
long sumMillis;
unsigned long duracion = 100;

// Codigo desactivacion
char codigoOf[4];
char codigoIn[4];
int noTecla = 0;

///Keypad///
const byte Filas=4;
const byte Columnas=4;
byte pinsFilas[Filas]={5,4,3,2};
byte pinsColumnas[Columnas]= {A0,A1,A2,A3};

char teclas[Filas][Columnas]=
{
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'},
};

// Variables globales
LiquidCrystal lcd(13,12,11,10,9,8);
Keypad Teclado= Keypad(makeKeymap(teclas), pinsFilas, pinsColumnas, Filas, Columnas);

void setup()
{
  pinMode(Buzzer,OUTPUT);
  pinMode(Relay, OUTPUT);
  digitalWrite(Relay, LOW);
  lcd.begin(16,2);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print (" INGRESE TIEMPO");
  lcd.setCursor(0,1);
  lcd.print (" DE ACTIVACION:");
  delay(3000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Tiempo => MM:SS");
  lcd.setCursor(0, 1);
  lcd.print("       :        ");

  while (tamanoAct < 2){
    lcd.setCursor(tamanoAct + 5, 1);
    lcd.cursor();
    char tecla = Teclado.getKey();
    tecla == noTecla;
    if (tecla != noTecla){
      if ((tecla != '*') && (tecla != '#') && (tecla != 'A') && (tecla != 'B') && (tecla != 'C') && (tecla != 'D')){
        lcd.print(tecla);
        tone(Buzzer, 250, 100);
        MMin[tamanoAct] = tecla;
        tamanoAct++; 
      }
    }
  }

  if (tamanoAct == 2) {
    lcd.setCursor(5, 1);
    lcd.print(MMin[0]);
    lcd.print(MMin[1]);
    cuentaMin = 10*((MMin[0]) - 48) + ((MMin[1] - 48));
    tamanoAct = 0;
  }

  while (tamanoAct<2){
    lcd.setCursor(tamanoAct + 8, 1);
    lcd.cursor();
    char tecla = Teclado.getKey();
    tecla == noTecla;
    if (tecla != noTecla){
      if ((tecla != '*') && (tecla != '#') && (tecla != 'A') && (tecla != 'B') && (tecla != 'C') && (tecla != 'D')){
        lcd.print(tecla);
        tone(Buzzer, 250, 100);
        SSeg[tamanoAct] = tecla;
        tamanoAct++; 
      }
    }
  }

  if(tamanoAct == 2){
    lcd.setCursor(8, 1);
    lcd.cursor();
    lcd.print(SSeg[0]);
    lcd.print(SSeg[1]);
    cuentaSeg = 10*((SSeg[0]) - 48) + ((SSeg[1] - 48));
    delay(2000);
    lcd.clear();
    tamanoAct = 0;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Definir codigo: ");

  while (tamanoAct < 4){
    lcd.setCursor(tamanoAct + 5, 1);
    lcd.cursor();
    char tecla = Teclado.getKey();
    tecla == noTecla;
    if (tecla != noTecla){
      if ((tecla != '*') && (tecla != '#')){
        lcd.print(tecla);
        tone(Buzzer, 250, 100);
        codigoOf[tamanoAct] = tecla;
        tamanoAct++; 
      }
    }
  }

  if (tamanoAct == 4){
    delay(500);
    lcd.noCursor();
    lcd.clear();
    lcd.home();
    lcd.setCursor(0, 0);
    lcd.print("Codigo definido: ");
    lcd.setCursor(6, 1);
    lcd.print(codigoOf[0]);
    lcd.print(codigoOf[1]);
    lcd.print(codigoOf[2]);
    lcd.print(codigoOf[3]);
    delay(2000);
    lcd.clear();
    tamanoAct = 0;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACTIVAR BOMBA=>*");
  
  while (tamanoAct<1){
    lcd.setCursor(7, 1);
    lcd.cursor();
    char tecla = Teclado.getKey();
    tecla == noTecla;
    if (tecla != noTecla){
      if (tecla == '*'){
        lcd.print(tecla);
        tone(Buzzer, 250, 100);
        tamanoAct++; 
      }
    }
  }

  if (tamanoAct == 1){
    digitalWrite(Relay, 1);
    delay(1000);
    digitalWrite(Relay, 0);
    lcd.clear();
    lcd.print ("BOMBA");
    lcd.setCursor(0, 1);
    lcd.print("ACTIVADA");
    delay(3000);
    lcd.clear();
    tamanoAct = 0;
  }
}

void loop()
{
  temporizador();
  char tecla2 = Teclado.getKey();

  if (tecla2 == '*'){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Codigo: ");

    while (tamanoAct < 4){
      temporizador();

      char tecla2 = Teclado.getKey();
      if (tecla2 == '#'){
        tamanoAct = 0;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Codigo: ");
      }
      else if (tecla2 != noTecla){
        lcd.setCursor(tamanoAct + 7, 0);
        lcd.cursor();
        lcd.print(tecla2);
        codigoIn[tamanoAct] = tecla2;
        tamanoAct++;
        tone(Buzzer, 250, 100);
        lcd.noCursor();
        lcd.setCursor(tamanoAct + 6, 0);
        lcd.print("*");
        lcd.setCursor(tamanoAct + 7, 0);
        lcd.cursor();
      }
    }

    if (tamanoAct == 4){
      if (codigoIn[0] == codigoOf[0] && codigoIn[1] == codigoOf[1] && codigoIn[2] == codigoOf[2] && codigoIn[3] == codigoOf[3]){
        digitalWrite(Relay, 0);
        lcd.noCursor();
        lcd.clear();
        lcd.home();
        lcd.setCursor(0, 0);
        lcd.print("Bomba desactiv.");
        tamanoAct = 0;
        delay(10000);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Resetea la bomba");
        delay(1000000);
      }

      else{
        lcd.noCursor();
        lcd.clear();
        lcd.home();
        lcd.setCursor(0, 0);
        lcd.print("Codigo incorrecto!");
        intento++;
       
        if (cuentaMin > 0){
          cuentaMin = cuentaMin/2;
        }
        if (cuentaSeg > 0){
          cuentaSeg = cuentaSeg/2;
        }
        if (intento ==2){
          intervalo = intervalo/2;
        }
        if (intento == 3){
          cuentaMin = 0;
          cuentaSeg = 0;
        }
        delay(1500);
        tamanoAct = 0;
      }
    }
  }
}

void temporizador()
{
  
  if ( cuentaMin < 0 )
  {
    if (intento == 3){
      digitalWrite(Relay, 1);
      tone(Buzzer,650);
      lcd.clear();
      lcd.home();
      lcd.setCursor(0, 0);
      lcd.print("BOMBA DETONADA");
      delay(10000);
    }
    else{
    digitalWrite(Relay, 1);
    lcd.noCursor();
    lcd.clear();
    lcd.home();
    lcd.setCursor(0, 0);
    lcd.print("TIEMPO TERMINADO");
    lcd.setCursor (0, 1);
    lcd.print("BYE BYE!");
    tone(Buzzer, 650);
    delay(10000);
    }
  }

  lcd.setCursor (0, 1);
  lcd.print ("Tiempo:");
  
  if (cuentaMin >= 10){
    lcd.setCursor (10, 1);
    lcd.print (cuentaMin);
  }
  if (cuentaMin < 10){
    lcd.setCursor (10, 1);
    lcd.print ('0');
    lcd.setCursor (11, 1);
    lcd.print (cuentaMin);
  }
  lcd.print (":");
  if (cuentaSeg >= 10){
    lcd.setCursor (13, 1);
    lcd.print (cuentaSeg);
  }
  if (cuentaSeg < 10){
    lcd.setCursor (13, 1);
    lcd.print ('0');
    lcd.setCursor (14, 1);
    lcd.print (cuentaSeg);
  }
  if (cuentaMin < 0){
    cuentaMin = 59;
  }
  if (cuentaSeg < 1){
    cuentaMin --;
    cuentaSeg = 59;
  }
  if (cuentaSeg > 0){
    unsigned long actMillis = millis();
    if (actMillis - sumMillis > intervalo){
      sumMillis = actMillis;
      cuentaSeg --;
       if ((cuentaSeg < 40) && (cuentaMin == 0)) {
        duracion = (((900 / -39) * cuentaSeg + 1023));
        tone(Buzzer, 650, duracion);
        delay(duracion);
      }
      else if ((cuentaSeg >= 40) || (cuentaMin > 0)) {
        tone(Buzzer, 650, 100);
        delay(30);
      }
      delay(50);
      noTone(Buzzer);
    }
  }
}
