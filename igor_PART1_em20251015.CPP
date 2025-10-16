#include <iostream>
#include <string>
#include <vector>
#include <limits>  
using namespace std;

struct Consulta {
    string nome;
    string especialidade;
    string data;
    string hora;
};

vector<Consulta> agenda;

void limparBuffer() {
    cin.clear(); 
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
}

void agendarConsulta() {
    Consulta nova;
    cout << "\n--- AGENDAR CONSULTA ---\n";
    cout << "Nome do paciente: ";
    getline(cin >> ws, nova.nome);
    cout << "Especialidade: ";
    getline(cin >> ws, nova.especialidade);
    cout << "Data (DD/MM/AAAA): ";
    getline(cin >> ws, nova.data);
    cout << "Hora (HH:MM): ";
    getline(cin >> ws, nova.hora);

    agenda.push_back(nova);
    cout << "\n✅ Consulta agendada com sucesso!\n";
}

void listarConsultas() {
    if (agenda.empty()) {
        cout << "\n📅 Nenhuma consulta agendada.\n";
        return;
    }
    cout << "\n--- CONSULTAS REGISTRADAS ---\n";
    for (size_t i = 0; i < agenda.size(); i++) {
        cout << i+1 << " - "
             << agenda[i].nome << " | "
             << agenda[i].especialidade << " | "
             << agenda[i].data << " | "
             << agenda[i].hora << endl;
    }
}

void reagendarConsulta() {
    listarConsultas();
    if (agenda.empty()) return;

    int opcao;
    cout << "\nDigite o número da consulta que deseja reagendar: ";

    if (!(cin >> opcao)) {
        cout << "\n❌ Entrada inválida. Digite apenas números.\n";
        limparBuffer();
        return;
    }
    limparBuffer();
    opcao--; 

    if (opcao < 0 || opcao >= (int)agenda.size()) {
        cout << "\n❌ Consulta inválida.\n";
        return;
    }

    cout << "\n--- REAGENDAR CONSULTA ---\n";
    cout << "Novo nome (atual: " << agenda[opcao].nome << "): ";
    getline(cin >> ws, agenda[opcao].nome);
    cout << "Nova especialidade (atual: " << agenda[opcao].especialidade << "): ";
    getline(cin >> ws, agenda[opcao].especialidade);
    cout << "Nova data (atual: " << agenda[opcao].data << "): ";
    getline(cin >> ws, agenda[opcao].data);
    cout << "Nova hora (atual: " << agenda[opcao].hora << "): ";
    getline(cin >> ws, agenda[opcao].hora);

    cout << "\n✅ Consulta reagendada com sucesso!\n";
}

void menu() {
    int opcao;
    do {
        cout << "\n===== MENU AGENDA DE CONSULTAS =====\n";
        cout << "1 - Agendar consulta\n";
        cout << "2 - Reagendar consulta\n";
        cout << "3 - Listar consultas\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cout << "\n❌ Entrada inválida. Digite apenas números.\n";
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: agendarConsulta(); break;
            case 2: reagendarConsulta(); break;
            case 3: listarConsultas(); break;
            case 0: cout << "\n Saindo...\n"; break;
            default: cout << "\n❌ Opção inválida!\n"; break;
        }
    } while (opcao != 0);
}

int main() {
    menu();
    return 0;
}
