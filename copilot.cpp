#include <iostream>
#include <fstream>
#include <string>

class ArquivoNumero {
private:
    std::string nomeArquivo;

public:
    ArquivoNumero(const std::string& nome) : nomeArquivo(nome) {}

    // Verifica se o arquivo existe tentando abrir para leitura
    bool arquivoExiste() const {
        std::ifstream arquivo(nomeArquivo);
        return arquivo.good(); // retorna true se conseguiu abrir
    }

    // Cria o arquivo e escreve um número
    void criarEEscrever(int numero) {
        std::ofstream arquivo(nomeArquivo); // cria novo ou sobrescreve
        if (arquivo.is_open()) {
            arquivo << numero;
            arquivo.close();
            std::cout << "Arquivo criado com número " << numero << ".\n";
        } else {
            std::cerr << "Erro ao criar o arquivo.\n";
        }
    }

    // Lê o número do arquivo
    int lerNumero() {
        std::ifstream arquivo(nomeArquivo);
        int numeroLido = 0;
        if (arquivo.is_open()) {
            arquivo >> numeroLido;
            arquivo.close();
            std::cout << "Número lido: " << numeroLido << "\n";
        } else {
            std::cerr << "Erro ao abrir o arquivo para leitura.\n";
        }
        return numeroLido;
    }

    // Verifica se o arquivo existe, senão cria com número padrão
    void verificarOuCriar(int numeroPadrao) {
        if (arquivoExiste()) {
            std::cout << "Arquivo existe. Lendo conteúdo...\n";
            lerNumero();
        } else {
            std::cout << "Arquivo não existe. Criando com número padrão...\n";
            criarEEscrever(numeroPadrao);
        }
    }
};


/**
 * Estou num projeto em c++ utilizando poo. Preciso gravar num arquivo txt os seguintes dados de uma consulta: int protocolo; string nome; string especialidade; string data; string hora; Depois de gravar essas informações, como serão várias consultas, vou precisa pesquisar pelo numero do protocolo uma determinada consulta para buscar os dados dessa consulta e apresentar na tela. Como posso fazer isso?
 */
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Consulta {
private:
    int protocolo;
    string nome;
    string especialidade;
    string data;
    string hora;

public:
    Consulta(int p, string n, string e, string d, string h)
        : protocolo(p), nome(n), especialidade(e), data(d), hora(h) {}

    int getProtocolo() const { return protocolo; }

    void salvarEmArquivo(const string& nomeArquivo) const {
        ofstream arquivo(nomeArquivo, ios::app); // abre em modo append
        if (arquivo.is_open()) {
            arquivo << protocolo << ";" << nome << ";" << especialidade << ";" << data << ";" << hora << "\n";
            arquivo.close();
        } else {
            cerr << "Erro ao abrir o arquivo para escrita.\n";
        }
    }

    static Consulta* buscarPorProtocolo(const string& nomeArquivo, int protocoloBuscado) {
        ifstream arquivo(nomeArquivo);
        string linha;
        while (getline(arquivo, linha)) {
            int p;
            string n, e, d, h;

            size_t pos = 0;
            size_t next;
            next = linha.find(';', pos);
            p = stoi(linha.substr(pos, next - pos));
            pos = next + 1;

            next = linha.find(';', pos);
            n = linha.substr(pos, next - pos);
            pos = next + 1;

            next = linha.find(';', pos);
            e = linha.substr(pos, next - pos);
            pos = next + 1;

            next = linha.find(';', pos);
            d = linha.substr(pos, next - pos);
            pos = next + 1;

            h = linha.substr(pos);

            if (p == protocoloBuscado) {
                return new Consulta(p, n, e, d, h);
            }
        }
        return nullptr; // não encontrado
    }

    void exibir() const {
        cout << "Protocolo: " << protocolo << "\n"
             << "Nome: " << nome << "\n"
             << "Especialidade: " << especialidade << "\n"
             << "Data: " << data << "\n"
             << "Hora: " << hora << "\n";
    }
};
