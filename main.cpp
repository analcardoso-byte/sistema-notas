#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
#include <ctime>

using namespace std;

int main () {
   
    SetConsoleOutputCP(65001);
    

    // Entrada 
    string nomes[20];
    int qtdAlunos;
    float notas[20][5];
    float media[20];
    int qtdDisciplinas;
    int opcaoInicial;

  
    do {
        // Processamento
        cout << "\n=== SISTEMA DE NOTAS V4.1 ===" << endl;
        cout << "1 - Novo relatório: " << endl;
        cout << "2 - Ver relatório salvos: " << endl;
        cout << "3 - Sobre o sistema: " << endl;
        cout << "0 - Sair" << endl; 
        cout << "Escolha uma opção: ";
        cin >> opcaoInicial;

        
        if (opcaoInicial == 1) {
            
            do {
                cout << "Quantidade de alunos (1 a 20): ";
                cin >> qtdAlunos;
            } while (qtdAlunos < 1 || qtdAlunos > 20); 

            cin.ignore(); 

            for (int i = 0; i < qtdAlunos; i++) {
                cout << "Nome do aluno " << i + 1 << ": "; 
                getline(cin, nomes[i]);
            }

            
            do {
                cout << "\nQuantidade de disciplinas (1 a 5): ";
                cin >> qtdDisciplinas;
            } while (qtdDisciplinas < 1 || qtdDisciplinas > 5);

            for (int i = 0; i < qtdAlunos; i++) {
                cout << "\nNotas de " << nomes[i] << ":" << endl;
                float soma = 0;
                for (int j = 0; j < qtdDisciplinas; j++){
                    do{
                        cout << "Nota da disciplina " << j + 1 << " (0 a 10): ";
                        cin >> notas[i][j];
                    } while (notas[i][j] < 0 || notas[i][j] > 10); 
                    soma += notas[i][j];
                }
                media[i] = soma / qtdDisciplinas;
            }

            // CLASSIFICAÇÃO E RELATÓRIO 
            cout << "\n=====================================" << endl;
            cout << "        RELATÓRIO DE NOTAS" << endl;
            cout << "=====================================" << endl;
            for (int i = 0; i < qtdAlunos; i++) {
                cout << "Aluno " << i + 1 << ": " << nomes[i] << endl;
                for (int j = 0; j < qtdDisciplinas; j++) {
                    cout << "  - Disc. " << j + 1 << ": " << notas[i][j] << endl;
                }
                cout << "  > Média: " << media[i] << endl;
                cout << "-------------------------------------" << endl;
            }

            int aprovados = 0, recuperacao = 0, reprovados = 0;

            cout << "\n=== STATUS DOS ALUNOS ===" << endl;
            for (int i = 0; i < qtdAlunos; i++) {
                cout << nomes[i] << " - Média: " << media[i] << " - ";
                
                if (media[i] >= 7.0) {
                    cout << "Aprovado" << endl;
                    aprovados++;
                } else if (media[i] >= 5.0) {
                    cout << "Recuperação" << endl;
                    recuperacao++;
                } else {
                    cout << "Reprovado" << endl;
                    reprovados++;
                }
            }

            cout << "\n=== RESUMO GERAL ===" << endl;
            cout << "Aprovados: " << aprovados << endl;
            cout << "Recuperação: " << recuperacao << endl;
            cout << "Reprovados: " << reprovados << endl;

        
            ofstream arquivo("relatorio.txt");

if (arquivo.is_open()) {
    //TAREFA 2
            time_t agora = time (0);
            char* dataHora = ctime (&agora);
            arquivo << "Data do relatório: " << dataHora;
}

            if (arquivo.is_open()) {
                arquivo << "=== RELÁTORIO ===" << endl;
                for (int i = 0; i < qtdAlunos; i++) {
                    arquivo << nomes[i] << " - Média:" << media[i] << " - ";
                    if (media[i] >= 7) {
                        arquivo << "Aprovado" << endl;
                    } else if (media[i] >= 5) {
                        arquivo << "Recuperação" << endl;
                    } else { 
                        arquivo << "Reprovado" << endl;
                    }
                }
                arquivo << "\nResumo: " << aprovados << " aprovados, " << recuperacao << " em recuperação, " << reprovados << " reprovados." << endl;
                arquivo.close();
                cout << "\n[Sucesso] Relatório salvo em relatorio.txt" << endl;
            } else {
                cout << "Erro ao criar arquivo." << endl;
            }
        } 
        
        else if (opcaoInicial == 2) {
            ifstream leitura ("relatorio.txt");
            if (leitura.is_open()){
                string linha;
                cout << "\n--- CONTEÚDO DO ARQUIVO ---" << endl;
                while (getline(leitura, linha)) {
                    cout << linha << endl;
                }
                leitura.close();
                cout << "---------------------------" << endl;
            } else {
                cout << "\nNenhum relatorio encontrado." << endl;
            }
        } 
        
        else if (opcaoInicial == 3) {
            cout << "\n=== SOBRE ===" << endl;
            cout << "Sistema de Notas v4.1" << endl;
            cout << "Desenvolvido por: Ana Laura Aparecida Miranda Cardoso" << endl;
            cout << "Turma: LOPAL 2026 - SENAI-SP" << endl;
        } 
        else if (opcaoInicial == 0) {
            cout << "\nSaindo do sistema..." << endl;
        } 
        else {
            cout << "\nOpção inválida!" << endl;
        }

    } while (opcaoInicial != 0); 
   
    return 0; 
}