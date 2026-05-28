// #include <DFRobotDFPlayerMini.h>

// HardwareSerial mySerial(2);
// DFRobotDFPlayerMini player;

// void setup() {
//   Serial.begin(115200);

//   mySerial.begin(9600, SERIAL_8N1, 16, 17);

//   Serial.println("Iniciando DFPlayer...");
//   bool teste= player.begin(mySerial);
//   delay(1000);

//   if (!teste) {
//     Serial.println("DFPlayer NAO detectado");
//     while (true);
//   }

//   Serial.println("DFPlayer OK");
//   Serial.println(teste);


//   player.volume(30);
//   delay(1000);
//   player.play(1);
// }

// void loop() {}


#include <DFRobotDFPlayerMini.h>

HardwareSerial mySerial(2);
DFRobotDFPlayerMini player;

// ---------------- DICIONÁRIO ----------------

typedef struct {
  char letra;
  int musica;
} Item;

Item dicionario[] = {
  {'A', 1},
  {'B', 2},
  {'C', 3},
  {'D', 4},
  {'E', 5},
  {'F', 6},
  {'G', 7},
  {'H', 8},
  {'I', 9},
  {'J', 10},
  {'K', 11},
  {'L', 12},
  {'M', 13},
  {'N', 14},
  {'O', 15},
  {'P', 16},
  {'Q', 17},
  {'R', 18},
  {'S', 19},
  {'T', 20},
  {'U', 21},
  {'V', 22},
  {'W', 23},
  {'X', 24},
  {'Y', 25},
  {'Z', 26}
};

// ---------------- BUSCA ----------------

int buscarMusica(char letra) {

  // converte minúscula para maiúscula
  if (letra >= 'a' && letra <= 'z') {
    letra = letra - 'a' + 'A';
  }

  int tamanho = sizeof(dicionario) / sizeof(dicionario[0]);

  for (int i = 0; i < tamanho; i++) {

    if (dicionario[i].letra == letra) {
      return dicionario[i].musica;
    }
  }

  return -1;
}

// ---------------- COMANDOS ----------------

void trata_comando(int comando, char letra) {

  player.volume(30);

  // comando 1
  if (comando == 1) {

    Serial.println("Tocando arquivo 27");
    player.playMp3Folder(27);
  }

  // comando 2
  else if (comando == 2) {

    Serial.println("Tocando arquivo 28");
    player.playMp3Folder(28);
  }

  // letras
  else {

    int musica = buscarMusica(letra);

    if (musica != -1) {

      Serial.print("Tocando letra: ");
      Serial.println(musica);

      player.playMp3Folder(musica);

    } else {

      Serial.println("Letra invalida");
    }
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // RX = GPIO16
  // TX = GPIO17
  mySerial.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("Iniciando DFPlayer...");

  bool teste = player.begin(mySerial);

  delay(1000);

  if (!teste) {

    Serial.println("DFPlayer NAO detectado");

    while (true);
  }

  Serial.println("DFPlayer OK");

  player.volume(30);

  delay(1000);

}

bool executou = false;

void loop() {

  if (!executou) {

    executou = true;

    // espera inicial
    delay(5000);

    for (char letra = 'A'; letra <= 'Z'; letra++) {

      Serial.print("Testando letra: ");
      Serial.println(letra);

      trata_comando(3, letra);

      // espera entre áudios
      delay(7000);
    }

    trata_comando(1, NULL);
    delay(7000);
    trata_comando(2, NULL);

  }
}