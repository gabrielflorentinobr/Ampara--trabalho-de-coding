// dados.hpp - conteúdo informativo do sistema "Rede de Proteção"
#pragma once
#include <string>
#include <vector>

struct Pergunta {
    std::string texto;
    bool grave;  // sinal de risco elevado
};

struct Contato {
    std::string numero;
    std::string nome;
    std::string descricao;
};

struct TipoViolencia {
    std::string nome;
    std::string descricao;
};

inline const std::vector<TipoViolencia> TIPOS = {
    {"Física", "Qualquer conduta que ofenda a integridade ou a saúde do corpo: empurrões, tapas, socos, estrangulamento."},
    {"Psicológica", "Humilhação, ameaça, chantagem, controle, isolamento de amigos e família, vigilância constante."},
    {"Sexual", "Forçar relação ou qualquer ato sexual sem consentimento, inclusive dentro de um relacionamento."},
    {"Patrimonial", "Reter, destruir ou controlar documentos, dinheiro, bens ou instrumentos de trabalho."},
    {"Moral", "Calúnia, difamação ou injúria: espalhar mentiras, expor a intimidade, xingar."},
    {"Assédio", "Cantadas insistentes, toques e comentários indesejados, no trabalho, na rua ou na internet."}
};

inline const std::vector<Pergunta> PERGUNTAS = {
    {"Ele(a) controla com quem você fala, aonde vai ou o que veste?", false},
    {"Você sente medo de discordar ou de contrariar essa pessoa?", false},
    {"Você é xingada, humilhada ou ridicularizada, em público ou em particular?", false},
    {"Essa pessoa controla seu dinheiro, seus documentos ou seu celular?", false},
    {"Você já foi forçada a ter relações ou a fazer algo sexual que não queria?", true},
    {"Você já foi empurrada, agredida ou machucada fisicamente?", true},
    {"Você já foi ameaçada de morte, ou ameaçada com arma ou faca?", true},
    {"Você já foi enforcada ou sufocada?", true}
};

inline const std::vector<std::string> CHECKLIST = {
    "Ter um contato de confiança (amiga, familiar, vizinha) que saiba da situação",
    "Combinar uma palavra-código para pedir ajuda sem levantar suspeita",
    "Deixar cópias de documentos (RG, CPF, certidões) com alguém de confiança",
    "Separar uma bolsa de emergência: documentos, remédios, chaves, roupas e dinheiro",
    "Saber o caminho de saída da casa e onde há ajuda por perto",
    "Guardar provas: prints, mensagens, fotos de lesões, laudos e registros",
    "Salvar os telefones 180, 190 e 192 de forma discreta",
    "Definir para onde ir caso precise sair de casa rapidamente",
    "Apagar o histórico de navegação após buscar ajuda online"
};

inline const std::vector<Contato> CONTATOS = {
    {"180", "Central de Atendimento à Mulher", "Gratuito, 24h. Orienta, acolhe e recebe denúncias."},
    {"190", "Polícia Militar", "Emergência: violência acontecendo ou risco imediato."},
    {"192", "SAMU", "Atendimento médico de urgência."},
    {"100", "Disque Direitos Humanos", "Denúncias de violações de direitos humanos."}
};
