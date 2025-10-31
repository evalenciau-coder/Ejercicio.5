#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include<locale.h>

using namespace std;


const string ACENTOS_UTF8 = 
    "\xC3\xA1\xC3\xA9\xC3\xAD\xC3\xB3\xC3\xBA" 
    "\xC3\x81\xC3\x89\xC3\x8D\xC3\x93\xC3\x9A" 
    "\xC3\xB1\xC3\x91";                        

const string BASES_ASCII = 
    "aeiou"
    "AEIOU"
    "nN";

// -----------------------------------------------------------------

string limpiar_texto(const string& texto) {
    string texto_limpio = "";
    
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        
        if (i + 1 < texto.length() && c == '\xC3') {
            string seq = texto.substr(i, 2);
            size_t pos = ACENTOS_UTF8.find(seq);

            if (pos != string::npos) {
                c = BASES_ASCII[pos / 2];
                i++;
            }
        }
        
        if (isalnum(static_cast<unsigned char>(c))) {
            texto_limpio += tolower(static_cast<unsigned char>(c));
        }
    }
    
    return texto_limpio;
}


bool es_palindromo(const string& texto) {
    string texto_limpio = limpiar_texto(texto);

    int izquierda = 0;
    int derecha = texto_limpio.length() - 1;

    while (izquierda < derecha) {
        if (texto_limpio[izquierda] != texto_limpio[derecha]) {
            return false;
        }
        izquierda++;
        derecha--;
    }

    return true;
}

int main() {
	setlocale(LC_ALL, "Spanish");
    string frase_1 = "Ana lleva al oso la avellana"; 
    string frase_2 = "Dábale arroz a la zorra el abad";
    string frase_3 = "¿Será palíndromo ó no lo será?"; 
    
    cout << "Frase 1 ('" << frase_1 << "'): " << (es_palindromo(frase_1) ? "VERDADERO" : "FALSO") << endl;
    cout << "Frase 2 ('" << frase_2 << "'): " << (es_palindromo(frase_2) ? "VERDADERO" : "FALSO") << endl;
    cout << "Frase 3 ('" << frase_3 << "'): " << (es_palindromo(frase_3) ? "VERDADERO" : "FALSO") << endl;

    return 0;
}
