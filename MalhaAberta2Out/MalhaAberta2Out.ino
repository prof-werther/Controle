#define pin_out1 3     // definição do pino de saída
#define pin_out2 5     // definição do pino de saída

#define pin_in1 A0     // definição do pino de entrada
#define pin_in2 A1     // definição do pino de entrada
#define Ts 100        // definição do tempo de processo

int entrada;          // entrada (0 a 1023)
int saida1;            // saída (0 a 255)
int saida2;            // saída (0 a 255)
int u1 = 0;            // entrada do processo em %
int u2 = 0;            // entrada do processo em %
int leitura1;
int leitura2;
float t1 = 0.0;
float t2 = 0.0;
float y = 0.0;          // saída do processo em %
unsigned long t_ref;  // tempo de referências

String comando = "";  // comando da serial


// =======================================================================
void setup() {
 t_ref = millis();          // atualiza t_ref
 Serial.begin(115200);      // abre a serial
 pinMode(pin_out1, OUTPUT);  // configura como entrada
 pinMode(pin_out2, OUTPUT);  // configura como entrada
}

// =======================================================================
void loop() { 
  if ((millis() - t_ref) >= Ts) {   // quando estourar Ts   
    t_ref = millis();               // atualiza t_ref
    // executa tarefas
    leEntrada();
    escreveSaida();
    escreveSerial(); 
  }

if (Serial.available()) {
  String comando = Serial.readStringUntil('\n');
  comando.trim();

  int separador = comando.indexOf(' ');

  if (separador != -1) {
    int primeiro = comando.substring(0, separador).toInt();
    int segundo = comando.substring(separador + 1).toInt();

    if (primeiro == 1) {
      u1 = segundo;
    }
    else if (primeiro == 2) {
      u2 = segundo;
    }
    else {
      u1 = primeiro;
      u2 = segundo;
    }
  }
}

}


// =======================================================================

void leEntrada() {
  leitura1 = analogRead(pin_in1);
  leitura2 = analogRead(pin_in2);

  t1 = leitura1 * (500.0 / 1024.0);
  t2 = leitura2 * (500.0 / 1024.0);

  y = t1 - t2;
}

// =======================================================================

void escreveSaida(){
  saida1 = map(u1, 0, 100, 0, 255);     // mapeia u para saída    
  saida2 = map(u2, 0, 100, 0, 255);     // mapeia u para saída       
  analogWrite(pin_out1, saida1);        // escreve saída
  analogWrite(pin_out2, saida2);        // escreve saída
}

// =======================================================================
void escreveSerial(){                 // escreve na serial
    Serial.print(u1);
    Serial.print(" ");
    Serial.print(u2);
    Serial.print(" ");
    Serial.print(t1);
    Serial.print(" ");          
    Serial.print(t2);
    Serial.print(" ");          
    Serial.println(y);

}

