#include<iostream>
#include<string>
#include<list>
#include<fstream>

using namespace std;

class Consulta{
    // inserir um numero de protocolo pra consulta 
    //para ser usado na pesquisa de uma consulta
    private:
        int protocolo;
        string nome;
        string especialidade;
        string data;
        string hora;
    public:
        // construtor
        Consulta(){}

    void setProtocolo(int p){
        protocolo = p;
    }  
};

// AGENDA
class Agenda{
    private:
        list<Consulta> agenda;
        Consulta c;
        string nomeArquivo = "agenda.txt";
    public:
        // construtor
        Agenda(){};

        void geraNrProtocolo(){
        /**
         * Consulta o ultimo protocolo registrado e cria o proximo
         * Se nao existir ultimo protocolo, inicia a numeracao
         */
            int novoProtocolo;
            if (arquivoExiste()){
                novoProtocolo = leProtocolo() + 1;
                c.setProtocolo(novoProtocolo);
                cout << "Novo protocolo: " << novoProtocolo << endl;
            } else {
                novoProtocolo = criaProtocolo() + 1;
                c.setProtocolo(novoProtocolo);
                cout << "Novo protocolo: " << novoProtocolo << endl;
            }
        }

        bool arquivoExiste() {  
        /**
         * Verifica se o arquivo existe e tenta abrir pra leitura
         */
            ifstream arquivo(nomeArquivo);
            return arquivo.good();
        }
            
        int leProtocolo(){
            ifstream arquivo(nomeArquivo);
            int protocolo = 0;

            if(arquivo.is_open()){
                arquivo >> protocolo;
                arquivo.close();
                cout << "Ultimo protocolo: " << protocolo << endl;
            } else {
                cout << "Erro ao abrir o arquivo..." << endl;
            }
            return protocolo;
        }

        int criaProtocolo() {
            ofstream arquivo(nomeArquivo);
            int protocolo = 0;

            if(arquivo.is_open()){
                arquivo << protocolo;
                arquivo.close();
                cout << "Arquivo criado com protocolo: " << protocolo << endl;
            } else {
                cout << "Erro ao criar o arquivo..." << endl;
            }
            return protocolo;
        }

        /**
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
         */
};

class Menu{
    public:
     int opcao;
     string continuar;
     
     // construtor
     Menu(){};

    void menuHome(){
        do{
            cout << "O que vc precisa fazer?" << endl;
            cout << "1. Registrar consulta" << endl;
            cout << "2. Reagendar consulta" << endl;
            cout << "0. Sair" << endl;
            cin >> opcao;
        // } while(continuar == 's' || continuar 'S')
        } while (opcao < 0 || opcao > 2);

        switch (opcao){
            case 1: // registrar consulta
                break;
            case 2: // reagendar consulta
                break;
            case 0: // sair
                break;
        }
    }

    void menuRegistra(){


    }
};

int main(){

    Agenda a;

    a.geraNrProtocolo();

    return 0;
}