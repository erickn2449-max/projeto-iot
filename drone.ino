const byte ECHO=5, TRIG=4, PIEZO=3;
const byte MA1=9, MA2=8;
const byte MB1=11, MB2=10;
const byte MC1=7, MC2=6;
const byte MD1=12, MD2=13;

void setup() {

  Serial.begin(9600);

  // Initialize motor control pins as OUTPUT
  pinMode(MD2, OUTPUT);
  pinMode(MD1, OUTPUT);
  pinMode(MB1, OUTPUT);
  pinMode(MB2, OUTPUT);
  pinMode(MC2, OUTPUT);
  pinMode(MC1, OUTPUT);
  pinMode(MA1, OUTPUT);
  pinMode(MA2, OUTPUT);

  pinMode(ECHO, INPUT);
  pinMode(TRIG, OUTPUT);

  pinMode(PIEZO, OUTPUT);

  tocarSomInicializacao();
}

void loop() {

  // =========================
  // Verificação de colisão
  // =========================

  verificarColisao();

  if(Serial.available() > 0){

    char comando = Serial.read();

    switch(comando) {

      case '1':
        frente();
        break;

      case '2':
        frenteDireita();
        break;

      case '3':
        frenteEsquerda();
        break;

      case '4':
        tras();
        break;

      case '5':
        trasDireita();
        break;

      case '6':
        trasEsquerda();
        break;

      case '7':
        planar();
        break;

      case '8':
        parar();
        break;
    }
  }
}

//////////////////////////////////////////

void frente() {
  
  digitalWrite(MD2, LOW);
  digitalWrite(MD1, HIGH);

  digitalWrite(MB2, LOW);
  digitalWrite(MB1, HIGH);

  digitalWrite(MA2, LOW);
  digitalWrite(MA1, HIGH);

  digitalWrite(MC2, LOW);
  digitalWrite(MC1, HIGH);

  Serial.println("Frente");
}

void frenteDireita() {

  digitalWrite(MD2, LOW);
  digitalWrite(MD1, HIGH);

  digitalWrite(MB2, LOW);
  digitalWrite(MB1, HIGH);

  digitalWrite(MA2, LOW);
  digitalWrite(MA1, LOW);

  digitalWrite(MC2, LOW);
  digitalWrite(MC1, LOW);

  Serial.println("Frente e Direita");
}

void frenteEsquerda() {

  digitalWrite(MD2, LOW);
  digitalWrite(MD1, LOW);

  digitalWrite(MB2, LOW);
  digitalWrite(MB1, LOW);

  digitalWrite(MA2, LOW);
  digitalWrite(MA1, HIGH);

  digitalWrite(MC2, LOW);
  digitalWrite(MC1, HIGH);

  Serial.println("Frente e Esquerda");
}

void tras() {

  digitalWrite(MD1, LOW);
  digitalWrite(MD2, HIGH);

  digitalWrite(MB1, LOW);
  digitalWrite(MB2, HIGH);

  digitalWrite(MA1, LOW);
  digitalWrite(MA2, HIGH);

  digitalWrite(MC1, LOW);
  digitalWrite(MC2, HIGH);

  Serial.println("Tras");
}

void trasDireita() {

  digitalWrite(MD1, LOW);
  digitalWrite(MD2, HIGH);

  digitalWrite(MB1, LOW);
  digitalWrite(MB2, HIGH);

  digitalWrite(MA2, LOW);
  digitalWrite(MA1, LOW);

  digitalWrite(MC2, LOW);
  digitalWrite(MC1, LOW);

  Serial.println("Tras e Direita");
}

void trasEsquerda() {

  digitalWrite(MD2, LOW);
  digitalWrite(MD1, LOW);

  digitalWrite(MB2, LOW);
  digitalWrite(MB1, LOW);

  digitalWrite(MA1, LOW);
  digitalWrite(MA2, HIGH);

  digitalWrite(MC1, LOW);
  digitalWrite(MC2, HIGH);

  Serial.println("Tras e Esquerda");
}


void planar() {

  digitalWrite(MD2, LOW);
  digitalWrite(MD1, HIGH);

  digitalWrite(MB2, HIGH);
  digitalWrite(MB1, LOW);

  digitalWrite(MA2, HIGH);
  digitalWrite(MA1, LOW);

  digitalWrite(MC2, LOW);
  digitalWrite(MC1, HIGH);
  
  Serial.println("Planar");
}


void parar() {

  digitalWrite(MD2, LOW);
  digitalWrite(MD1, LOW);

  digitalWrite(MB1, LOW);
  digitalWrite(MB2, LOW);

  digitalWrite(MA1, LOW);
  digitalWrite(MA2, LOW);

  digitalWrite(MC1, LOW);
  digitalWrite(MC2, LOW);

  Serial.println("Parado");
}

float detectarDistancia() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duracao =
      pulseIn(ECHO, HIGH, 30000);

  float distancia =
      duracao * 0.0343 / 2.0;

  return distancia;
}

// =====================================
// Anti-colisão
// =====================================

void verificarColisao() {

  float distancia = detectarDistancia();

  if(distancia < 15.0 && distancia > 0) {

    parar();

    tone(PIEZO, 1200, 200);

    Serial.println("COLISAO!");
  }
}

// =====================================
// Som de inicialização
// =====================================

void tocarSomInicializacao() {

  // Frequências das notas (Hz)
  int notas[] = {
    523, // C5
    659, // E5
    784, // G5
    1047,// C6
    784  // G5
  };

  // Duração de cada nota (ms)
  int duracoes[] = {
    120,
    120,
    120,
    180,
    220
  };

  // Toca as 5 notas
  for (int i = 0; i < 5; i++) {

    tone(PIEZO, notas[i], duracoes[i]);

    // pequena pausa entre notas
    delay(duracoes[i] + 40);
  }

  // garante que o som pare
  noTone(PIEZO);
}
