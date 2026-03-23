#include <iostream>
#include <iomanip>
using namespace std;

const int FILEIRAS = 15;
const int POLTRONAS = 40;

bool teatro[FILEIRAS][POLTRONAS] = {};

double precoFileira(int fileira) {
    if (fileira <= 5)  return 50.00;
    if (fileira <= 10) return 30.00;
    return 15.00;
}

void reservarPoltrona() {
    int fileira, poltrona;

    cout << "\n--- RESERVAR POLTRONA ---\n";

    do {
        cout << "Fileira (1-15): ";
        cin >> fileira;
        if (fileira < 1 || fileira > 15)
            cout << "Fileira invalida! Digite um valor entre 1 e 15.\n";
    } while (fileira < 1 || fileira > 15);

    do {
        cout << "Poltrona (1-40): ";
        cin >> poltrona;
        if (poltrona < 1 || poltrona > 40)
            cout << "Poltrona invalida! Digite um valor entre 1 e 40.\n";
    } while (poltrona < 1 || poltrona > 40);

    int f = fileira - 1;
    int p = poltrona - 1;

    if (teatro[f][p]) {
        cout << "\n[!] Lugar ja ocupado! Escolha outra poltrona.\n";
    } else {
        teatro[f][p] = true;
        cout << "\n[OK] Poltrona " << poltrona << " da fileira " << fileira << " reservada com sucesso!\n";
    }
}

void mapaOcupacao() {
    cout << "\n--- MAPA DE OCUPACAO ---\n\n";
    cout << "     ";
    for (int p = 1; p <= POLTRONAS; p++)
        cout << (p % 10);
    cout << "\n     ";
    for (int p = 0; p < POLTRONAS; p++)
        cout << "-";
    cout << "\n";

    for (int f = 0; f < FILEIRAS; f++) {
        cout << "F" << setw(2) << setfill('0') << (f + 1) << " |";
        for (int p = 0; p < POLTRONAS; p++)
            cout << (teatro[f][p] ? '#' : '.');
        cout << "\n";
    }

    cout << setfill(' ');
    cout << "\nLegenda: '.' = Vago   '#' = Ocupado\n";
}

void faturamento() {
    int totalOcupados = 0;
    double totalValor = 0.0;

    for (int f = 0; f < FILEIRAS; f++) {
        double preco = precoFileira(f + 1);
        for (int p = 0; p < POLTRONAS; p++) {
            if (teatro[f][p]) {
                totalOcupados++;
                totalValor += preco;
            }
        }
    }

    cout << "\n--- FATURAMENTO ---\n";
    cout << "Qtde de lugares ocupados: " << totalOcupados << "\n";
    cout << fixed << setprecision(2);
    cout << "Valor da bilheteria:      R$ " << totalValor << "\n";
}

int main() {
    int opcao;

    cout << "============================\n";
    cout << "   SISTEMA DE BILHETERIA    \n";
    cout << "============================\n";

    do {
        cout << "\n--- MENU ---\n";
        cout << "0. Finalizar\n";
        cout << "1. Reservar poltrona\n";
        cout << "2. Mapa de ocupacao\n";
        cout << "3. Faturamento\n";
        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 0: cout << "\nSistema encerrado. Ate logo!\n"; break;
            case 1: reservarPoltrona(); break;
            case 2: mapaOcupacao();     break;
            case 3: faturamento();      break;
            default: cout << "\nOpcao invalida! Tente novamente.\n";
        }

    } while (opcao != 0);

    return 0;
}