#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

const int MAX_CONTAS = 100;
const int MAX_MOVIMENTACOES = 10000;

int numeroConta[MAX_CONTAS], tipoConta[MAX_CONTAS];
string nomeCliente[MAX_CONTAS], cpf[MAX_CONTAS];
double saldo[MAX_CONTAS];
bool contaAtiva[MAX_CONTAS];
int quantidadeContas = 0;

int contaMovimentacao[MAX_MOVIMENTACOES];
char tipoMovimentacao[MAX_MOVIMENTACOES];
double valorMovimentacao[MAX_MOVIMENTACOES];
int quantidadeMovimentacoes = 0;

void carregarContas() {
    ifstream arquivo("contas.txt");
    if (arquivo.is_open()) {
        int i = 0;
        while (i < MAX_CONTAS && arquivo >> numeroConta[i]) {
            arquivo.ignore();
            getline(arquivo, nomeCliente[i], ';');
            getline(arquivo, cpf[i], ';');
            arquivo >> tipoConta[i];
            arquivo.ignore();
            arquivo >> saldo[i];
            arquivo.ignore();
            arquivo >> contaAtiva[i];
            if (!arquivo) break;
            i++;
        }
        quantidadeContas = i;
        arquivo.close();
    }
}

void salvarContas() {
    ofstream arquivo("contas.txt");
    if (arquivo.is_open()) {
        arquivo << fixed << setprecision(2);
        for (int i = 0; i < quantidadeContas; i++) {
            arquivo << numeroConta[i] << ";" << nomeCliente[i] << ";"
                    << cpf[i] << ";" << tipoConta[i] << ";"
                    << saldo[i] << ";" << contaAtiva[i] << endl;
        }
        arquivo.close();
        if (!arquivo) cout << "Erro ao gravar contas.txt.\n";
    } else {
        cout << "Erro ao abrir contas.txt para gravacao.\n";
    }
}

void carregarMovimentacoes() {
    ifstream arquivo("movimentacoes.txt");
    if (arquivo.is_open()) {
        int i = 0;
        while (i < MAX_MOVIMENTACOES && arquivo >> contaMovimentacao[i]) {
            arquivo.ignore();
            arquivo >> tipoMovimentacao[i];
            arquivo.ignore();
            arquivo >> valorMovimentacao[i];
            if (!arquivo) break;
            i++;
        }
        quantidadeMovimentacoes = i;
        arquivo.close();
    }
}

void salvarMovimentacoes() {
    ofstream arquivo("movimentacoes.txt");
    if (arquivo.is_open()) {
        arquivo << fixed << setprecision(2);
        // Gravo todo o historico, incluindo as movimentacoes carregadas.
        for (int i = 0; i < quantidadeMovimentacoes; i++) {
            arquivo << contaMovimentacao[i] << ";"
                    << tipoMovimentacao[i] << ";"
                    << valorMovimentacao[i] << endl;
        }
        arquivo.close();
        if (!arquivo) cout << "Erro ao gravar movimentacoes.txt.\n";
    } else {
        cout << "Erro ao abrir movimentacoes.txt para gravacao.\n";
    }
}

int main() {
    int opcao = -1;
    cout << fixed << setprecision(2);

    // Recupero os dados antes de mostrar o menu.
    carregarContas();
    carregarMovimentacoes();

    do {
        cout << "\nBANCO - INF101\n"
             << "1 - Cadastrar conta\n"
             << "2 - Listar contas\n"
             << "3 - Consultar conta\n"
             << "4 - Depositar\n"
             << "5 - Sacar\n"
             << "6 - Transferir\n"
             << "7 - Exibir extrato\n"
             << "0 - Sair\nOpcao: ";
        if (!(cin >> opcao)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcao invalida.\n";
            opcao = -1;
            continue;
        }

        switch (opcao) {
            case 1: {
                if (quantidadeContas == MAX_CONTAS) {
                    cout << "Limite de contas atingido.\n";
                    break;
                }
                int numero, tipo;
                string nome, documento;
                double inicial;
                cout << "Numero da conta: ";
                cin >> numero;
                bool repetido = false;
                for (int i = 0; i < quantidadeContas; i++) {
                    if (numeroConta[i] == numero) repetido = true;
                }
                if (!cin || numero <= 0 || repetido) {
                    cout << "Numero invalido ou ja cadastrado.\n";
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nome do cliente: ";
                getline(cin, nome);
                cout << "CPF: ";
                getline(cin, documento);
                if (nome.empty() || documento.empty() ||
                    nome.find(';') != string::npos || documento.find(';') != string::npos) {
                    cout << "Preencha nome e CPF sem ponto e virgula.\n";
                    break;
                }
                cout << "Tipo (1 - Corrente / 2 - Poupanca): ";
                cin >> tipo;
                if (!cin || (tipo != 1 && tipo != 2)) {
                    cout << "Tipo invalido.\n";
                    break;
                }
                cout << "Saldo inicial: ";
                cin >> inicial;
                if (!cin || inicial < 0) {
                    cout << "Saldo invalido.\n";
                    break;
                }
                if (inicial > 0 && quantidadeMovimentacoes == MAX_MOVIMENTACOES) {
                    cout << "Limite de movimentacoes atingido.\n";
                    break;
                }
                int i = quantidadeContas;
                numeroConta[i] = numero;
                nomeCliente[i] = nome;
                cpf[i] = documento;
                tipoConta[i] = tipo;
                saldo[i] = inicial;
                contaAtiva[i] = true;
                quantidadeContas++;
                if (inicial > 0) {
                    int m = quantidadeMovimentacoes;
                    contaMovimentacao[m] = numero;
                    tipoMovimentacao[m] = 'D';
                    valorMovimentacao[m] = inicial;
                    quantidadeMovimentacoes++;
                    salvarMovimentacoes();
                }
                salvarContas();
                cout << "Cadastro realizado.\n";
                break;
            }
            case 2: {
                if (quantidadeContas == 0) cout << "Nenhuma conta cadastrada.\n";
                for (int i = 0; i < quantidadeContas; i++) {
                    cout << "\nConta: " << numeroConta[i]
                         << "\nCliente: " << nomeCliente[i]
                         << "\nCPF: " << cpf[i]
                         << "\nTipo: " << tipoConta[i]
                         << "\nSaldo: R$ " << saldo[i]
                         << "\nSituacao: " << (contaAtiva[i] ? "Ativa" : "Inativa") << "\n";
                }
                break;
            }
            case 3:
            case 4:
            case 5:
            case 6:
            case 7: {
                int numero, posicao = -1;
                cout << "Numero da conta: ";
                cin >> numero;
                if (!cin) break;
                for (int i = 0; i < quantidadeContas; i++) {
                    if (numeroConta[i] == numero) posicao = i;
                }
                if (posicao == -1) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                if (opcao == 3) {
                    cout << "Cliente: " << nomeCliente[posicao]
                         << "\nConta: " << numeroConta[posicao]
                         << "\nCPF: " << cpf[posicao]
                         << "\nTipo: " << tipoConta[posicao]
                         << "\nSaldo: R$ " << saldo[posicao]
                         << "\nSituacao: " << (contaAtiva[posicao] ? "Ativa" : "Inativa") << "\n";
                    break;
                }
                if (opcao == 7) {
                    cout << "Extrato de " << nomeCliente[posicao] << "\n";
                    bool encontrou = false;
                    for (int i = 0; i < quantidadeMovimentacoes; i++) {
                        if (contaMovimentacao[i] == numero) {
                            cout << tipoMovimentacao[i] << " - R$ " << valorMovimentacao[i] << "\n";
                            encontrou = true;
                        }
                    }
                    if (!encontrou) cout << "Nenhuma movimentacao.\n";
                    cout << "Saldo atual: R$ " << saldo[posicao] << "\n";
                    break;
                }
                if (!contaAtiva[posicao]) {
                    cout << "Conta inativa.\n";
                    break;
                }
                int destino = -1;
                if (opcao == 6) {
                    int numeroDestino;
                    cout << "Numero da conta de destino: ";
                    cin >> numeroDestino;
                    if (!cin) break;
                    for (int i = 0; i < quantidadeContas; i++) {
                        if (numeroConta[i] == numeroDestino) destino = i;
                    }
                    if (destino == -1 || destino == posicao) {
                        cout << "Conta de destino invalida.\n";
                        break;
                    }
                    if (!contaAtiva[destino]) {
                        cout << "Conta de destino inativa.\n";
                        break;
                    }
                }
                int registros = (opcao == 6 ? 2 : 1);
                if (quantidadeMovimentacoes + registros > MAX_MOVIMENTACOES) {
                    cout << "Limite de movimentacoes atingido.\n";
                    break;
                }
                double valor;
                cout << "Valor: ";
                cin >> valor;
                if (!cin || valor <= 0) {
                    cout << "Valor invalido.\n";
                    break;
                }
                if (opcao != 4 && valor > saldo[posicao]) {
                    cout << "Saldo insuficiente.\n";
                    break;
                }
                int m = quantidadeMovimentacoes;
                contaMovimentacao[m] = numero;
                valorMovimentacao[m] = valor;
                if (opcao == 4) {
                    saldo[posicao] += valor;
                    tipoMovimentacao[m] = 'D';
                } else {
                    saldo[posicao] -= valor;
                    tipoMovimentacao[m] = 'S';
                }
                quantidadeMovimentacoes++;
                if (opcao == 6) {
                    // Registro a saida na origem e a entrada no destino.
                    saldo[destino] += valor;
                    m = quantidadeMovimentacoes;
                    contaMovimentacao[m] = numeroConta[destino];
                    tipoMovimentacao[m] = 'D';
                    valorMovimentacao[m] = valor;
                    quantidadeMovimentacoes++;
                }
                salvarContas();
                salvarMovimentacoes();
                cout << "Operacao realizada.\n";
                break;
            }
            case 0:
                cout << "Programa encerrado.\n";
                break;
            default:
                cout << "Opcao invalida.\n";
        }
        if (!cin) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (opcao != 0);

    return 0;
}