#include <iostream>
#include <string>
#include <limits>

using namespace std;

int main() {
    const int MAX_CONTAS = 5;

    // Usei vários vetores em vez de struct. Pra saber os dados de uma conta, é só olhar o mesmo índice em todos os vetores.
    int numeroConta[MAX_CONTAS], tipoConta[MAX_CONTAS];
    string nomeCliente[MAX_CONTAS], cpf[MAX_CONTAS];
    double saldo[MAX_CONTAS];
    bool contaAtiva[MAX_CONTAS];

    int quantidade = 0;
    int opcao = 0;

    do {
        cout << "\n====== Banco do Kauã - INF101 ======\n";
        cout << "1 - Cadastrar conta\n";
        cout << "2 - Consultar conta\n";
        cout << "3 - Verificar saldo\n";
        cout << "4 - Alterar tipo da conta\n";
        cout << "5 - Ativar/Desativar conta\n";
        cout << "6 - Sair\n";
        cout << "Opcao: ";

        // Coloquei esse tratamento aqui porque se o usuário digitar uma letra, o 'cin' quebra e o programa ficava num loop infinito.
        if (!(cin >> opcao)) {
            if (cin.eof()) {
                return 0;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Digite uma opcao numerica.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcao) {
            case 1: {
                if (quantidade == MAX_CONTAS) {
                    cout << "Limite de cinco contas atingido.\n";
                    break;
                }

                int numeroNovo = 0;
                bool repetido;

                do {
                    cout << "Numero da conta: ";

                    if (!(cin >> numeroNovo)) {
                        if (cin.eof()) {
                            return 0;
                        }

                        cin.clear();
                        numeroNovo = 0;
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    repetido = false;

                    // Passo pelo vetor pra ver se o número digitado já existe. 
                    // Botei o break pra sair do for assim que achar, pra não ficar procurando à toa.
                    for (int i = 0; i < quantidade; i++) {
                        if (numeroConta[i] == numeroNovo) {
                            repetido = true;
                            break; 
                        }
                    }

                    if (numeroNovo <= 0) {
                        cout << "O numero deve ser maior que zero.\n";
                    } else if (repetido) {
                        cout << "Esse numero ja esta cadastrado.\n";
                    }

                } while (numeroNovo <= 0 || repetido);

                cout << "Nome do titular: ";

                if (!getline(cin, nomeCliente[quantidade])) {
                    return 0;
                }

                cout << "CPF do titular: ";

                if (!getline(cin, cpf[quantidade])) {
                    return 0;
                }

                int tipoNovo = 0;

                do {
                    cout << "Tipo (1 - Corrente, 2 - Poupanca): ";

                    if (!(cin >> tipoNovo)) {
                        if (cin.eof()) {
                            return 0;
                        }

                        cin.clear();
                        tipoNovo = 0;
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (tipoNovo != 1 && tipoNovo != 2) {
                        cout << "Digite 1 ou 2.\n";
                    }

                } while (tipoNovo != 1 && tipoNovo != 2);

                double saldoNovo = -1;
                bool entradaValida;

                do {
                    cout << "Saldo inicial (use ponto para centavos): R$ ";

                    if (!(cin >> saldoNovo)) {
                        if (cin.eof()) {
                            return 0;
                        }
                        cin.clear();
                        entradaValida = false;
                    } else {
                        entradaValida = true;
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (!entradaValida || saldoNovo < 0) {
                        cout << "O saldo deve ser um numero maior ou igual a zero.\n";
                    }

                } while (!entradaValida || saldoNovo < 0);

                numeroConta[quantidade] = numeroNovo;
                tipoConta[quantidade] = tipoNovo;
                saldo[quantidade] = saldoNovo;
                contaAtiva[quantidade] = true;

                quantidade++;

                cout << "Conta cadastrada e ativada!\n";
                break;
            }

            // Juntei do 2 ao 5 num bloco só porque em todos eles a primeira coisa que preciso fazer é buscar a conta.
            case 2:
            case 3:
            case 4:
            case 5: {
                if (quantidade == 0) {
                    cout << "Nenhuma conta cadastrada.\n";
                    break;
                }

                int numeroBusca;

                cout << "Digite o numero da conta: ";

                if (!(cin >> numeroBusca)) {
                    if (cin.eof()) {
                        return 0;
                    }

                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Numero invalido.\n";
                    break;
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                int posicao = -1;

                // Procuro a conta no vetor. Se achar, salvo em qual índice ela tá pra usar nos if/else lá embaixo.
                for (int i = 0; i < quantidade; i++) {
                    if (numeroConta[i] == numeroBusca) {
                        posicao = i;
                        break; 
                    }
                }

                if (posicao == -1) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                if (opcao == 2) {
                    cout << "Numero: " << numeroConta[posicao] << '\n';
                    cout << "Titular: " << nomeCliente[posicao] << '\n';
                    cout << "CPF: " << cpf[posicao] << '\n';

                    if (tipoConta[posicao] == 1) {
                        cout << "Tipo: Corrente\n";
                    } else {
                        cout << "Tipo: Poupanca\n";
                    }

                    if (contaAtiva[posicao]) {
                        cout << "Status: Ativa\n";
                    } else {
                        cout << "Status: Desativada\n";
                    }
                }

                else if (opcao == 3) {
                    if (contaAtiva[posicao]) {
                        cout << "Saldo: R$ " << saldo[posicao] << '\n';
                    } else {
                        cout << "Conta desativada.\n";
                    }
                }

                else if (opcao == 4) {
                    if (!contaAtiva[posicao]) {
                        cout << "Ative a conta antes de alterar o tipo.\n";
                        break;
                    }

                    int novoTipo = 0;

                    do {
                        cout << "Novo tipo (1 - Corrente, 2 - Poupanca): ";

                        if (!(cin >> novoTipo)) {
                            if (cin.eof()) {
                                return 0;
                            }

                            cin.clear();
                            novoTipo = 0;
                        }

                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        if (novoTipo != 1 && novoTipo != 2) {
                            cout << "Digite 1 ou 2.\n";
                        }

                    } while (novoTipo != 1 && novoTipo != 2);

                    tipoConta[posicao] = novoTipo;

                    cout << "Tipo alterado com sucesso.\n";
                }

                else {
                    // Pra ativar ou desativar, eu só pego o estado atual e inverto. Se tava true, vira false e vice-versa.
                    contaAtiva[posicao] = !contaAtiva[posicao];

                    if (contaAtiva[posicao]) {
                        cout << "Conta ativada.\n";
                    } else {
                        cout << "Conta desativada.\n";
                    }
                }

                break;
            }

            case 6:
                cout << "Programa encerrado.\n";
                break;

            default:
                cout << "Opcao invalida. Escolha de 1 a 6.\n";
        }

    } while (opcao != 6);

    return 0;
}