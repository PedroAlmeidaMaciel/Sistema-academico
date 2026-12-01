#include "BancoDeDados.h"
#include "Sistema.h"
#include <cstdlib>
#include <iostream>

int main() {

    std::string dadosConexao =
        "host=localhost port=5432 dbname=academico user=academico password=academico";
    const char* variavel = std::getenv("DATABASE_URL");
    if (variavel != nullptr) {
        dadosConexao = variavel;
    }

    try {
        BancoDeDados banco(dadosConexao);
        Sistema sistema(banco);
        sistema.executar();
    } catch (const pqxx::broken_connection&) {
        std::cout << "[ERRO] Não foi possível conectar ao banco de dados." << std::endl;
        std::cout << "Verifique se o PostgreSQL está rodando (docker compose up -d)." << std::endl;
        return 1;
    }
    return 0;
}
