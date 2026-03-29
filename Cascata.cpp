#include <iostream>
#include <string>
#include <windows.h>   // mover cursor
#include <thread>
#include <chrono>

using namespace std;

// Função para posicionar o cursor
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int main() {
    string mensagem;

    cout << "Digite uma mensagem: ";
    getline(cin, mensagem);

    system("cls");

    const int larguraTela = 80;   // largura padrão do console
    int colunaInicial = (larguraTela - mensagem.length()) / 2;

    // Mostrar mensagem centralizada na linha 5
    gotoxy(colunaInicial, 5);
    cout << mensagem;

    this_thread::sleep_for(chrono::milliseconds(1000));

    // Efeito cascata (cada letra desce)
    for (int i = 0; i < mensagem.length(); i++) {

        for (int linha = 5; linha <= 20; linha++) {

            // Apaga posição anterior
            if (linha > 5) {
                gotoxy(colunaInicial + i, linha - 1);
                cout << " ";
            }

            // Desenha letra na nova posição
            gotoxy(colunaInicial + i, linha);
            cout << mensagem[i];

            this_thread::sleep_for(chrono::milliseconds(50));
        }
    }

    // Garantir mensagem completa na linha 20
    gotoxy(colunaInicial, 20);
    cout << mensagem;

    gotoxy(0, 22);
    system("pause");
    return 0;
}