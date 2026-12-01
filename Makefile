CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
BIBLIOTECAS = -lpqxx -lpq

FONTES = src/main.cpp src/Pessoa.cpp src/Aluno.cpp src/Disciplina.cpp \
         src/Nota.cpp src/BancoDeDados.cpp src/Sistema.cpp

sistema: $(FONTES) src/*.h
	$(CXX) $(CXXFLAGS) $(FONTES) -o sistema $(BIBLIOTECAS)

executar: sistema
	./sistema

testes: testes/testes.cpp src/Nota.cpp src/Nota.h
	$(CXX) $(CXXFLAGS) testes/testes.cpp src/Nota.cpp -o executar_testes
	./executar_testes

limpar:
	rm -f sistema executar_testes

.PHONY: executar testes limpar
