#ifndef UTILS_H
#define UTILS_H

#include <iomanip>
#include <sstream>
#include <string>

inline std::string coluna(const std::string& texto, int largura) {
    int caracteres = 0;
    for (unsigned char c : texto) {
        if ((c & 0xC0) != 0x80) {   
            caracteres++;
        }
    }
    std::string resultado = texto;
    for (int i = caracteres; i < largura; i++) {
        resultado += " ";
    }
    return resultado;
}


inline std::string numero(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    std::string texto = saida.str();
    for (char& c : texto) {
        if (c == '.') {
            c = ',';
        }
    }
    return texto;
}

#endif
