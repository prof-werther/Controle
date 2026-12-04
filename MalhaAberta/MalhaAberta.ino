// ===========================================================================
// IFSC - Câmpus Araranguá
// SISTEMA DE CONTROLE EM MALHA ABERTA
// Prof. Dr. Werther Serralheiro
//
// Neste algoritmo, o usuário envia pela serial a entrada do processo u
// e o sistema adquire a saída do processo y, printando na serial
//
// ===========================================================================


#define pin_out1 3     // definição do pino de saída
#define pin_out2 5     // definição do pino de saída
#define pin_in A0     // definição do pino de entrada
#define Ts 100        // definição do tempo de processo

int entrada;          // entrada (0 a 1023)
int saida;            // saída (0 a 255)
int u = 0;            // entrada do processo em %
float y = 0;          // saída do processo em %
unsigned long t_ref;  // tempo de referências

String comando = "";  // comando da serial


// =======================================================================
void setup() {
 t_ref = millis();          // atualiza t_ref
 Serial.begin(115200);      // abre a serial
 pinMode(pin_out, OUTPUT);  // configura como entrada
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

  if (Serial.available()) {                 // se entrar algo na serial
    comando = Serial.readStringUntil('\n'); // ler
    comando.trim();                         // interpretar
    u = comando.toInt();                    // gravar em u
  }
}


// =======================================================================

void leEntrada(){
    entrada = analogRead(pin_in);     // lê a entrada
    y = (entrada/1024.0)*100.0;       // 0 a 100% da grandeza de entrada  
}

// =======================================================================

void escreveSaida(){
  saida = map(u, 0, 100, 0, 255);     // mapeia u para saída       
  analogWrite(pin_out, saida);        // escreve saída
}

// =======================================================================
void escreveSerial(){                 // escreve na serial
    Serial.print(u); 
    Serial.print(" ");          
    Serial.println(y);
}

