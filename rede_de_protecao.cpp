#include <iostream>
#include <string>
#include <limits>
#include <clocale>

using namespace std;

// Mostra os canais oficiais de atendimento no Brasil.
void mostrarEmergencia() {
    cout << "\n=== EM CASO DE EMERGENCIA ===\n";
    cout << "190 - Policia Militar: emergencia imediata.\n";
    cout << "Ligue se houver perigo imediato e procure um local seguro, se possivel.\n";
    cout << "Se nao puder falar com seguranca, tente pedir ajuda a uma pessoa de confianca.\n";
}

void mostrarCanais() {
    cout << "\n=== CANAIS DE APOIO ===\n";
    cout << "180 - Central de Atendimento a Mulher.\n";
    cout << "     Orientacao, acolhimento e registro de denuncias.\n";
    cout << "190 - Policia Militar, em situacoes de emergencia.\n";
    cout << "Disque 100 - Direitos Humanos, para receber e encaminhar denuncias\n";
    cout << "             de violacoes de direitos humanos.\n";
    cout << "\nOs canais podem ter procedimentos e horarios especificos.\n";
    cout << "Em risco imediato, priorize o 190.\n";
}

void mostrarOrientacoes() {
    cout << "\n=== ORIENTACOES ===\n";
    cout << "1. Se estiver em perigo, procure um local seguro e acione ajuda.\n";
    cout << "2. Compartilhe o que esta acontecendo com alguem de confianca,\n";
    cout << "   se isso nao aumentar o risco.\n";
    cout << "3. Guarde mensagens ou outras evidencias somente se for seguro.\n";
    cout << "4. Busque atendimento especializado pelo canal 180.\n";
    cout << "5. Voce nao e culpada pela violencia sofrida e merece acolhimento.\n";
}

void mostrarPlanoSeguranca() {
    cout << "\n=== PLANO DE SEGURANCA ===\n";
    cout << "- Identifique um local seguro para onde possa ir.\n";
    cout << "- Combine uma palavra-codigo com pessoa de confianca.\n";
    cout << "- Mantenha acessiveis documentos e contatos importantes,\n";
    cout << "  se preparar isso nao aumentar o risco.\n";
    cout << "- Verifique se seu celular ou computador esta sendo monitorado.\n";
    cout << "- Apague historicos apenas se isso for seguro; apagar pode chamar\n";
    cout << "  atencao em algumas situacoes.\n";
    cout << "- Adapte estas sugestoes a sua realidade. Nao existe plano unico.\n";
}

void mostrarSobre() {
    cout << "\n=== SOBRE O PROJETO ===\n";
    cout << "Rede de Protecao e um prototipo academico em C++.\n";
    cout << "Seu objetivo e reunir orientacoes e canais de apoio em um menu simples.\n";
    cout << "O programa nao registra denuncias, nao rastreia usuarios e nao envia\n";
    cout << "dados pela internet. Ele nao substitui atendimento profissional.\n";
}

int main() {
    setlocale(LC_ALL, "");

    int opcao = 0;

    do {
        cout << "\n====================================\n";
        cout << "          REDE DE PROTECAO\n";
        cout << "====================================\n";
        cout << "Apoio e informacao para mulheres\n\n";
        cout << "1 - Emergencia\n";
        cout << "2 - Canais de apoio\n";
        cout << "3 - Orientacoes sobre violencia e assedio\n";
        cout << "4 - Plano de seguranca\n";
        cout << "5 - Sobre o projeto\n";
        cout << "0 - Sair\n";
        cout << "\nEscolha uma opcao: ";

        if (!(cin >> opcao)) {
            cout << "\nEntrada invalida. Digite apenas o numero da opcao.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (opcao) {
            case 1:
                mostrarEmergencia();
                break;
            case 2:
                mostrarCanais();
                break;
            case 3:
                mostrarOrientacoes();
                break;
            case 4:
                mostrarPlanoSeguranca();
                break;
            case 5:
                mostrarSobre();
                break;
            case 0:
                cout << "\nVoce saiu da Rede de Protecao. Cuide-se!\n";
                break;
            default:
                cout << "\nOpcao inexistente. Tente novamente.\n";
        }

    } while (opcao != 0);

    return 0;
}
