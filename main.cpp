#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <locale.h>
using namespace std;

#define FILEIRAS  15
#define POLTRONAS 40

int** criaTeatro()
{
    int i;
    int j;
    int **mat;

    mat = (int**)malloc(FILEIRAS * sizeof(int*));

    for(i = 0; i < FILEIRAS; ++i)
    {
        mat[i] = (int*)malloc(POLTRONAS * sizeof(int));
        for(j = 0; j < POLTRONAS; ++j)
            mat[i][j] = 0;
    }

    return mat;
}

void liberaTeatro(int **mat)
{
    int i;

    for(i = 0; i < FILEIRAS; ++i)
        free(mat[i]);

    free(mat);
}

void reservarPoltrona(int **mat)
{
    int fileira;
    int poltrona;
    int i;
    int j;

    cout << "\n--- RESERVAR POLTRONA ---" << endl;

    do
    {
        cout << "Fileira  (1 a " << FILEIRAS << "): ";
        cin  >> fileira;
        if(fileira < 1 || fileira > FILEIRAS)
            cout << "Fileira invalida! Tente novamente." << endl;
    } while(fileira < 1 || fileira > FILEIRAS);

    do
    {
        cout << "Poltrona (1 a " << POLTRONAS << "): ";
        cin  >> poltrona;
        if(poltrona < 1 || poltrona > POLTRONAS)
            cout << "Poltrona invalida! Tente novamente." << endl;
    } while(poltrona < 1 || poltrona > POLTRONAS);

    i = fileira  - 1;
    j = poltrona - 1;

    if(mat[i][j] == 1)
    {
        cout << "\n[!] Lugar ja ocupado! Escolha outro." << endl;
    }
    else
    {
        mat[i][j] = 1;
        cout << "\n[OK] Reserva realizada com sucesso!"
             << " Fileira " << fileira
             << ", Poltrona " << poltrona << "." << endl;
    }
}

void mapaOcupacao(int **mat)
{
    int i;
    int j;
    int *p;

    cout << "\n--- MAPA DE OCUPACAO ---" << endl;
    cout << "Legenda:  '.' = vago   '#' = ocupado" << endl;
    cout << endl;

    cout << "  ";
    for(j = 1; j <= POLTRONAS; ++j)
    {
        if(j % 10 == 1){
			cout << setw(4) << j;
        	cout << "       ";
	    }
	}
	
	cout << endl;

    for(i = 0; i < FILEIRAS; ++i)
    {
        cout << "F" << setw(2) << (i + 1) << " ";

        p = mat[i]; 
        for(j = 0; j < POLTRONAS; ++j)
        {
            cout << ((*p) == 1 ? '#' : '.');
            if((j + 1) % 10 == 0) cout << " ";
            p++;
        }
        cout << endl;
    }
}

void faturamento(int **mat)
{
    int    i;
    int    j;
    int    ocupados;
    double total;
    double preco;
    int    *p;

    ocupados = 0;
    total    = 0.0;

    for(i = 0; i < FILEIRAS; ++i)
    {
        if(i < 5)       preco = 50.00;
        else if(i < 10) preco = 30.00;
        else            preco = 15.00;

        p = mat[i];
        for(j = 0; j < POLTRONAS; ++j)
        {
            if((*p) == 1)
            {
                ocupados++;
                total += preco;
            }
            p++;
        }
    }

    cout << "\n--- FATURAMENTO ---" << endl;
    cout << "Qtde de lugares ocupados: \t" << ocupados << endl;
    cout << fixed << setprecision(2);
    cout << "Valor da bilheteria:      \tR$ " << total << endl;
}

int main(int argc, char** argv)
{
    int **mat;
    int opcao;

    setlocale(LC_ALL, "");

    mat = criaTeatro();
    cout << "=== SISTEMA DE CONTROLE DE OCUPACAO DO TEATRO ===" << endl;

    do
    {
		system("cls");
        cout << "\n--- MENU ---" << endl;
        cout << "0. Finalizar"         << endl;
        cout << "1. Reservar poltrona" << endl;
        cout << "2. Mapa de ocupacao"  << endl;
        cout << "3. Faturamento"       << endl;
        cout << "Escolha uma opcao: ";
        cin  >> opcao;

        switch(opcao)
        {
            case 0:
                cout << "\nEncerrando sistema. Ate logo!" << endl;
                break;
            case 1:
                reservarPoltrona(mat);
                break;
            case 2:
                mapaOcupacao(mat);
                break;
            case 3:
                faturamento(mat);
                break;
            default:
                cout << "[!] Opcao invalida! Tente novamente." << endl;
        }
        
        if (opcao != 0) {
    		cout << "\nPressione ENTER para continuar...";
    		cin.ignore(); 
    		cin.get();   
		}
    } while(opcao != 0);

    liberaTeatro(mat);

    return 0;
}
