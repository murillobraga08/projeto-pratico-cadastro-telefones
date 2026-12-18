/*
 * Universidade Federal do Para
 * Programacao de Computadores I - 2026.4 - Profa. Regiane Kawasaki
 * Projeto Pratico 1: Sistema de Cadastro em Arquivos
 * Tema: Telefones e smartphones
 * Campos: identificador, nome ou codigo, fabricante, ano de criacao e descricao
 * Equipe: Daniel Rond de Jesus dos Santos
 *         Luiz Pedro de Araujo Amorim
 *         Murillo Braga dos Santos
 */

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

const string ARQUIVO = "telefones.csv";
const string CABECALHO = "# identificador;nome ou codigo;fabricante;ano de criacao;descricao";
const char SEPARADOR = ';';
const int CAPACIDADE_INICIAL = 40, INCREMENTO = 10;
const int ANO_MINIMO = 1876, ANO_MAXIMO = 2026, MAIOR_ID = 999999999;
const int LARGURA = 80, COLUNA_NUMERO = 6, RECUO = 12;
const int LIMITE_NOME = 28, LIMITE_FABRICANTE = 20, LIMITE_DESCRICAO = LARGURA - RECUO;
const int POR_PAGINA = 10;

struct telefone {
    int identificador;
    string nome;
    string fabricante;
    int anoCriacao;
    string descricao;
};

// ---------- Textos e tela ----------
void desenharLinha (char simbolo) {
    cout << string(LARGURA, simbolo) << endl;
}
int contarCaracteres (string texto) {
    int total = 0;
    for (int i = 0; i < (int) texto.size(); i++) {
        int codigo = (unsigned char) texto[i];
        if (codigo < 128 or codigo > 191)
            total++;
    }
    return total;
}
int contarDigitos (int numero) {
    if (numero < 10)
        return 1;
    return 1 + contarDigitos(numero / 10);
}
void imprimirColuna (string texto, int largura) {
    cout << texto << string(max(0, largura - contarCaracteres(texto)), ' ');
}
void imprimirNumero (int numero, int largura) {
    cout << string(max(0, largura - contarDigitos(numero)), ' ') << numero;
}
void imprimirTitulo (string titulo) {
    cout << endl;
    desenharLinha('=');
    imprimirColuna("", (LARGURA - contarCaracteres(titulo)) / 2);
    cout << titulo << endl;
    desenharLinha('=');
}
string limpar (string texto) {
    int inicio = 0, fim = (int) texto.size() - 1;
    while (inicio <= fim and (texto[inicio] == ' ' or texto[inicio] == '\t' or texto[inicio] == '\r'))
        inicio++;
    while (fim >= inicio and (texto[fim] == ' ' or texto[fim] == '\t' or texto[fim] == '\r'))
        fim--;
    return texto.substr(inicio, fim - inicio + 1);
}
string minusculas (string texto) {
    for (int i = 0; i < (int) texto.size(); i++)
        if (texto[i] >= 'A' and texto[i] <= 'Z')
            texto[i] = texto[i] - 'A' + 'a';
    return texto;
}
bool contemTrecho (string texto, string trecho) {
    return minusculas(texto).find(minusculas(trecho)) != string::npos;
}
bool converterInteiro (string texto, int &valor) {
    bool valido = !texto.empty() and texto.size() <= 9;
    valor = 0;
    for (int i = 0; valido and i < (int) texto.size(); i++) {
        valido = texto[i] >= '0' and texto[i] <= '9';
        valor = valor * 10 + (texto[i] - '0');
    }
    return valido;
}

// ---------- Leitura do teclado (sempre uma linha inteira) ----------
string lerTexto (string mensagem, int limite, bool aceitaVazio) {
    string entrada;
    bool valido = false;
    do {
        cout << mensagem;
        getline(cin, entrada);
        entrada = limpar(entrada);
        if (entrada.empty() and !aceitaVazio)
            cout << "  O campo nao pode ficar vazio." << endl;
        else if (entrada.find(SEPARADOR) != string::npos)
            cout << "  O caractere ; nao e permitido, pois separa os campos no arquivo." << endl;
        else if (contarCaracteres(entrada) > limite)
            cout << "  Texto muito longo. Use no maximo " << limite << " caracteres." << endl;
        else
            valido = true;
    } while (!valido and cin);
    return entrada;
}
// Com aceitaVazio, um ENTER mantem o valorAtual (usado na alteracao).
int lerInteiro (string mensagem, int minimo, int maximo, bool aceitaVazio, int valorAtual) {
    string entrada;
    int valor = minimo;
    bool valido = false;
    do {
        cout << mensagem;
        getline(cin, entrada);
        entrada = limpar(entrada);
        if (entrada.empty() and aceitaVazio) {
            valor = valorAtual;
            valido = true;
        } else if (converterInteiro(entrada, valor) and valor >= minimo and valor <= maximo) {
            valido = true;
        } else {
            cout << "  Valor invalido. Digite um numero inteiro entre " << minimo << " e " << maximo << "." << endl;
        }
    } while (!valido and cin);
    if (!valido)
        valor = minimo;
    return valor;
}
bool confirmar (string mensagem) {
    string resposta;
    do {
        cout << mensagem;
        getline(cin, resposta);
        resposta = minusculas(limpar(resposta));
        if (resposta != "s" and resposta != "n")
            cout << "  Responda apenas com S (sim) ou N (nao)." << endl;
    } while (resposta != "s" and resposta != "n" and cin);
    return resposta == "s";
}
void pausar () {
    string entrada;
    cout << endl << "Pressione ENTER para continuar...";
    getline(cin, entrada);
}

// ---------- Vetor dinamico ----------
telefone *aumentarCapacidade (telefone *v, int quantidade, int &capacidade) {
    telefone *novo = new telefone[capacidade + INCREMENTO];
    copy(v, v + quantidade, novo);
    capacidade += INCREMENTO;
    delete[] v;
    return novo;
}
telefone *inserirNoFinal (telefone *v, int &quantidade, int &capacidade, telefone registro) {
    if (quantidade == capacidade)
        v = aumentarCapacidade(v, quantidade, capacidade);
    v[quantidade] = registro;
    quantidade++;
    return v;
}
// Removidos tem identificador negativo e nao entram na contagem.
int contarAtivos (telefone *v, int ate) {
    int ativos = 0;
    for (int i = 0; i < ate; i++)
        if (v[i].identificador > 0)
            ativos++;
    return ativos;
}
// Posicao (1, 2, 3...) do registro entre os ativos, que e o numero mostrado na tela.
int ordem (telefone *v, int posicao) {
    return contarAtivos(v, posicao + 1);
}
// Busca sequencial com sentinela: para assim que encontra, sem sair do vetor.
int buscarPorIdentificador (telefone *v, int quantidade, int identificador) {
    int i = 0, posicao = -1;
    while (i < quantidade and posicao == -1) {
        if (v[i].identificador == identificador)
            posicao = i;
        i++;
    }
    return posicao;
}

// ---------- Arquivo ----------
// Divide a linha pelos ';' e valida os 5 campos. Retorna false se a linha estiver fora do formato.
bool extrairTelefone (string linha, telefone &registro) {
    string campos[5];
    int atual = 0;
    for (int i = 0; i < (int) linha.size(); i++)
        if (linha[i] == SEPARADOR)
            atual++;
        else if (atual < 5)
            campos[atual] += linha[i];
    bool valido = atual == 4;
    for (int i = 0; i < 5; i++) {
        campos[i] = limpar(campos[i]);
        valido = valido and !campos[i].empty();
    }
    registro.nome = campos[1];
    registro.fabricante = campos[2];
    registro.descricao = campos[4];
    return valido and converterInteiro(campos[0], registro.identificador) and registro.identificador > 0 and converterInteiro(campos[3], registro.anoCriacao) and registro.anoCriacao >= ANO_MINIMO and registro.anoCriacao <= ANO_MAXIMO;
}
telefone *carregarArquivo (int &quantidade, int &capacidade, int &proximoId) {
    ifstream arquivo(ARQUIVO);
    string linha;
    telefone registro;
    int numeroLinha = 0, ignoradas = 0;
    telefone *v = new telefone[CAPACIDADE_INICIAL];
    capacidade = CAPACIDADE_INICIAL;
    quantidade = 0;
    proximoId = 1;
    imprimirTitulo("CADASTRO DE TELEFONES E SMARTPHONES");
    if (!arquivo) {
        cout << "  O arquivo " << ARQUIVO << " nao foi encontrado." << endl;
        cout << "  O cadastro comecara vazio e o arquivo sera criado na primeira gravacao." << endl;
        return v;
    }
    while (getline(arquivo, linha)) {
        numeroLinha++;
        linha = limpar(linha);
        // linhas vazias e o cabecalho (iniciado por #) sao ignorados
        if (!linha.empty() and linha[0] != '#') {
            if (extrairTelefone(linha, registro) and buscarPorIdentificador(v, quantidade, registro.identificador) == -1) {
                v = inserirNoFinal(v, quantidade, capacidade, registro);
                proximoId = max(proximoId, registro.identificador + 1);
            } else {
                ignoradas++;
                cout << "  Aviso: linha " << numeroLinha << " ignorada (formato invalido ou identificador repetido)." << endl;
            }
        }
    }
    cout << "  Arquivo de dados ............ " << ARQUIVO << endl;
    cout << "  Telefones carregados ........ " << quantidade << endl;
    cout << "  Linhas ignoradas ............ " << ignoradas << endl;
    cout << "  Capacidade do vetor ......... " << capacidade << " posicoes (comeca com "
         << CAPACIDADE_INICIAL << " e cresce de " << INCREMENTO << " em " << INCREMENTO << ")" << endl;
    return v;
}
// Grava so os ativos e compacta o vetor: e aqui que a remocao logica vira definitiva.
void gravarArquivo (telefone *v, int &quantidade, bool &pendente) {
    int removidos = quantidade - contarAtivos(v, quantidade);
    ofstream arquivo(ARQUIVO);
    imprimirTitulo("GRAVAR ALTERACOES NO ARQUIVO");
    if (!arquivo) {
        cout << "Erro: nao foi possivel gravar o arquivo " << ARQUIVO << "." << endl;
        return;
    }
    arquivo << CABECALHO << endl;
    int ativos = 0;
    for (int i = 0; i < quantidade; i++) {
        if (v[i].identificador > 0) {
            arquivo << v[i].identificador << SEPARADOR << v[i].nome << SEPARADOR << v[i].fabricante
                    << SEPARADOR << v[i].anoCriacao << SEPARADOR << v[i].descricao << endl;
            v[ativos] = v[i];
            ativos++;
        }
    }
    quantidade = ativos;
    pendente = false;
    cout << "Arquivo " << ARQUIVO << " gravado com " << quantidade << " telefone(s)." << endl;
    if (removidos > 0)
        cout << removidos << " telefone(s) removido(s) foram apagados definitivamente." << endl;
}

// ---------- Exibicao ----------
void imprimirCabecalhoTabela () {
    desenharLinha('-');
    imprimirColuna("  Nº", COLUNA_NUMERO);
    imprimirColuna("  ID", COLUNA_NUMERO);
    imprimirColuna("Nome ou codigo", LIMITE_NOME + 2);
    imprimirColuna("Fabricante", LIMITE_FABRICANTE + 2);
    cout << "Ano" << endl;
    imprimirColuna("", RECUO);
    cout << "Descricao" << endl;
    desenharLinha('-');
}
void imprimirTelefone (telefone registro, int numero) {
    imprimirNumero(numero, COLUNA_NUMERO - 2);
    cout << "  ";
    imprimirNumero(registro.identificador, COLUNA_NUMERO - 2);
    cout << "  ";
    imprimirColuna(registro.nome, LIMITE_NOME + 2);
    imprimirColuna(registro.fabricante, LIMITE_FABRICANTE + 2);
    cout << registro.anoCriacao << endl;
    imprimirColuna("", RECUO);
    cout << registro.descricao << endl;
}
void exibirTelefone (telefone *v, int posicao) {
    imprimirCabecalhoTabela();
    imprimirTelefone(v[posicao], ordem(v, posicao));
    desenharLinha('-');
}
// Mostra do inicio-esimo ao fim-esimo ativo, na ordem do vetor, pausando a cada pagina.
void listarIntervalo (telefone *v, int quantidade, int inicio, int fim) {
    int numero = 0, exibidos = 0, i = 0;
    bool continuar = true;
    string resposta;
    imprimirCabecalhoTabela();
    while (i < quantidade and numero < fim and continuar) {
        if (v[i].identificador > 0) {
            numero++;
            if (numero >= inicio) {
                imprimirTelefone(v[i], numero);
                exibidos++;
                if (exibidos % POR_PAGINA == 0 and numero < fim) {
                    desenharLinha('-');
                    cout << "Exibidos " << exibidos << " de " << fim - inicio + 1 << ". ENTER para continuar ou S para parar: ";
                    getline(cin, resposta);
                    continuar = minusculas(resposta) != "s" and cin;
                    if (continuar)
                        imprimirCabecalhoTabela();
                }
            }
        }
        i++;
    }
    desenharLinha('-');
    cout << exibidos << " telefone(s) exibido(s)." << endl;
}
void mostrarCadastro (telefone *v, int quantidade, bool apenasTrecho) {
    int ativos = contarAtivos(v, quantidade);
    if (apenasTrecho)
        imprimirTitulo("MOSTRAR UM TRECHO DO CADASTRO");
    else
        imprimirTitulo("TODOS OS TELEFONES CADASTRADOS");
    if (ativos == 0) {
        cout << "Nao ha telefones cadastrados." << endl;
    } else if (!apenasTrecho) {
        listarIntervalo(v, quantidade, 1, ativos);
    } else {
        cout << "Ha " << ativos << " telefone(s), numerados de 1 a " << ativos << " na ordem em que estao armazenados." << endl;
        int inicio = lerInteiro("Posicao inicial: ", 1, ativos, false, 0);
        int fim = lerInteiro("Posicao final: ", inicio, ativos, false, 0);
        listarIntervalo(v, quantidade, inicio, fim);
    }
}

// ---------- Buscas (um subprograma por campo) ----------
// Usado pelas buscas: mostra o registro encontrado, com o cabecalho antes do primeiro.
void exibirEncontrado (telefone *v, int posicao, int &encontrados) {
    if (encontrados == 0)
        imprimirCabecalhoTabela();
    imprimirTelefone(v[posicao], ordem(v, posicao));
    encontrados++;
}
int buscarPorNome (telefone *v, int quantidade, string trecho) {
    int encontrados = 0;
    for (int i = 0; i < quantidade; i++)
        if (v[i].identificador > 0 and contemTrecho(v[i].nome, trecho))
            exibirEncontrado(v, i, encontrados);
    return encontrados;
}
int buscarPorFabricante (telefone *v, int quantidade, string trecho) {
    int encontrados = 0;
    for (int i = 0; i < quantidade; i++)
        if (v[i].identificador > 0 and contemTrecho(v[i].fabricante, trecho))
            exibirEncontrado(v, i, encontrados);
    return encontrados;
}
int buscarPorAno (telefone *v, int quantidade, int anoInicial, int anoFinal) {
    int encontrados = 0;
    for (int i = 0; i < quantidade; i++)
        if (v[i].identificador > 0 and v[i].anoCriacao >= anoInicial and v[i].anoCriacao <= anoFinal)
            exibirEncontrado(v, i, encontrados);
    return encontrados;
}
int buscarPorDescricao (telefone *v, int quantidade, string palavra) {
    int encontrados = 0;
    for (int i = 0; i < quantidade; i++)
        if (v[i].identificador > 0 and contemTrecho(v[i].descricao, palavra))
            exibirEncontrado(v, i, encontrados);
    return encontrados;
}
void menuBusca (telefone *v, int quantidade) {
    int encontrados = -1, posicao, anoInicial;
    imprimirTitulo("BUSCAR TELEFONE");
    cout << "  [1] Por identificador" << endl;
    cout << "  [2] Por nome ou codigo (completo ou parte dele)" << endl;
    cout << "  [3] Por fabricante" << endl;
    cout << "  [4] Por intervalo de ano de criacao" << endl;
    cout << "  [5] Por palavra-chave na descricao" << endl;
    cout << "  [0] Voltar ao menu principal" << endl;
    desenharLinha('-');
    switch (lerInteiro("Escolha o tipo de busca: ", 0, 5, false, 0)) {
        case 1:
            posicao = buscarPorIdentificador(v, quantidade, lerInteiro("Identificador: ", 1, MAIOR_ID, false, 0));
            if (posicao == -1)
                cout << "Nenhum telefone ativo possui esse identificador." << endl;
            else
                exibirTelefone(v, posicao);
            break;
        case 2:
            encontrados = buscarPorNome(v, quantidade, lerTexto("Nome ou codigo: ", LIMITE_NOME, false));
            break;
        case 3:
            encontrados = buscarPorFabricante(v, quantidade, lerTexto("Fabricante: ", LIMITE_FABRICANTE, false));
            break;
        case 4:
            anoInicial = lerInteiro("Ano inicial: ", ANO_MINIMO, ANO_MAXIMO, false, 0);
            encontrados = buscarPorAno(v, quantidade, anoInicial, lerInteiro("Ano final: ", anoInicial, ANO_MAXIMO, false, 0));
            break;
        case 5:
            encontrados = buscarPorDescricao(v, quantidade, lerTexto("Palavra-chave: ", LIMITE_DESCRICAO, false));
            break;
    }
    if (encontrados == 0) {
        cout << "Nenhum telefone encontrado." << endl;
    } else if (encontrados > 0) {
        desenharLinha('-');
        cout << encontrados << " telefone(s) encontrado(s)." << endl;
    }
}

// ---------- Inserir, alterar, remover e restaurar ----------
telefone *inserirTelefone (telefone *v, int &quantidade, int &capacidade, int &proximoId, bool &pendente) {
    telefone novo;
    imprimirTitulo("INSERIR NOVO TELEFONE");
    novo.identificador = proximoId;
    cout << "Identificador gerado automaticamente: " << novo.identificador << endl;
    novo.nome = lerTexto("Nome ou codigo: ", LIMITE_NOME, false);
    novo.fabricante = lerTexto("Fabricante: ", LIMITE_FABRICANTE, false);
    novo.anoCriacao = lerInteiro("Ano de criacao: ", ANO_MINIMO, ANO_MAXIMO, false, 0);
    novo.descricao = lerTexto("Descricao: ", LIMITE_DESCRICAO, false);
    imprimirCabecalhoTabela();
    imprimirTelefone(novo, contarAtivos(v, quantidade) + 1);
    desenharLinha('-');
    if (confirmar("Confirma o cadastro? (S/N): ")) {
        int capacidadeAntes = capacidade;
        v = inserirNoFinal(v, quantidade, capacidade, novo);
        if (capacidade != capacidadeAntes)
            cout << "Vetor cheio: capacidade ampliada de " << capacidadeAntes << " para " << capacidade << " posicoes." << endl;
        proximoId++;
        pendente = true;
        cout << "Telefone inserido no final do cadastro." << endl;
    } else {
        cout << "Cadastro cancelado." << endl;
    }
    return v;
}
// Pede o identificador de um telefone ativo e mostra o registro. Retorna -1 se nao existir.
int escolherTelefone (telefone *v, int quantidade) {
    int posicao = buscarPorIdentificador(v, quantidade, lerInteiro("Identificador do telefone: ", 1, MAIOR_ID, false, 0));
    if (posicao == -1)
        cout << "Nenhum telefone ativo possui esse identificador." << endl;
    else
        exibirTelefone(v, posicao);
    return posicao;
}
// Le um texto novo; com ENTER, mantem o atual.
string manterOuTrocar (string mensagem, int limite, string atual) {
    string texto = lerTexto(mensagem, limite, true);
    if (texto.empty())
        return atual;
    return texto;
}
void alterarTelefone (telefone *v, int quantidade, bool &pendente) {
    imprimirTitulo("ALTERAR DADOS DE UM TELEFONE");
    int posicao = escolherTelefone(v, quantidade);
    if (posicao == -1)
        return;
    telefone alterado = v[posicao];
    cout << "Digite os novos dados ou apenas ENTER para manter o valor atual." << endl;
    alterado.nome = manterOuTrocar("Nome ou codigo: ", LIMITE_NOME, alterado.nome);
    alterado.fabricante = manterOuTrocar("Fabricante: ", LIMITE_FABRICANTE, alterado.fabricante);
    alterado.anoCriacao = lerInteiro("Ano de criacao: ", ANO_MINIMO, ANO_MAXIMO, true, alterado.anoCriacao);
    alterado.descricao = manterOuTrocar("Descricao: ", LIMITE_DESCRICAO, alterado.descricao);
    cout << endl << "Dados apos a alteracao:" << endl;
    imprimirCabecalhoTabela();
    imprimirTelefone(alterado, ordem(v, posicao));
    desenharLinha('-');
    if (confirmar("Confirma a alteracao? (S/N): ")) {
        v[posicao] = alterado;
        pendente = true;
        cout << "Dados alterados com sucesso." << endl;
    } else {
        cout << "Alteracao cancelada." << endl;
    }
}
// Remocao logica: o identificador fica negativo ate a proxima gravacao.
void removerTelefone (telefone *v, int quantidade, bool &pendente) {
    imprimirTitulo("REMOVER TELEFONE");
    int posicao = escolherTelefone(v, quantidade);
    if (posicao == -1)
        return;
    if (confirmar("Confirma a remocao? (S/N): ")) {
        v[posicao].identificador = -v[posicao].identificador;
        pendente = true;
        cout << "Telefone marcado como removido." << endl;
        cout << "Ele sera apagado definitivamente na proxima gravacao do arquivo." << endl;
    } else {
        cout << "Remocao cancelada." << endl;
    }
}
void restaurarTelefone (telefone *v, int quantidade) {
    int removidos = quantidade - contarAtivos(v, quantidade);
    imprimirTitulo("RESTAURAR TELEFONE REMOVIDO");
    if (removidos == 0) {
        cout << "Nao ha telefones removidos aguardando gravacao." << endl;
        return;
    }
    cout << "Telefones removidos que ainda nao foram apagados do arquivo:" << endl;
    for (int i = 0; i < quantidade; i++) {
        if (v[i].identificador < 0) {
            cout << "  ID ";
            imprimirNumero(-v[i].identificador, 4);
            cout << "  " << v[i].nome << " (" << v[i].fabricante << ", " << v[i].anoCriacao << ")" << endl;
        }
    }
    int identificador = lerInteiro("Identificador do telefone a restaurar: ", 1, MAIOR_ID, false, 0);
    int posicao = buscarPorIdentificador(v, quantidade, -identificador);
    if (posicao == -1) {
        cout << "Esse identificador nao esta na lista de removidos." << endl;
    } else {
        v[posicao].identificador = identificador;
        cout << "Telefone restaurado na mesma posicao em que estava." << endl;
    }
}

// ---------- Estatisticas ----------
void imprimirEstatistica (string rotulo, int valor) {
    imprimirColuna("  " + rotulo, 40);
    cout << valor << endl;
}
void mostrarEstatisticas (telefone *v, int quantidade, int capacidade, int proximoId) {
    int ativos = contarAtivos(v, quantidade);
    int antigo = -1, recente = -1, exibidos = 0;
    imprimirTitulo("ESTATISTICAS DO CADASTRO");
    imprimirEstatistica("Telefones ativos", ativos);
    imprimirEstatistica("Removidos aguardando gravacao", quantidade - ativos);
    imprimirEstatistica("Posicoes ocupadas no vetor", quantidade);
    imprimirEstatistica("Capacidade atual do vetor", capacidade);
    imprimirEstatistica("Posicoes livres no vetor", capacidade - quantidade);
    imprimirEstatistica("Proximo identificador", proximoId);
    if (ativos == 0)
        return;
    for (int i = 0; i < quantidade; i++) {
        if (v[i].identificador > 0) {
            if (antigo == -1 or v[i].anoCriacao < v[antigo].anoCriacao)
                antigo = i;
            if (recente == -1 or v[i].anoCriacao > v[recente].anoCriacao)
                recente = i;
        }
    }
    imprimirColuna("  Telefone mais antigo", 40);
    cout << v[antigo].nome << " (" << v[antigo].anoCriacao << ")" << endl;
    imprimirColuna("  Telefone mais recente", 40);
    cout << v[recente].nome << " (" << v[recente].anoCriacao << ")" << endl;
    desenharLinha('-');
    cout << "  Telefones por fabricante:" << endl;
    // Para cada fabricante, conta so na primeira vez em que ele aparece no vetor.
    for (int i = 0; i < quantidade; i++) {
        bool primeiraVez = v[i].identificador > 0;
        int total = 0;
        for (int j = 0; j < quantidade; j++) {
            if (v[j].identificador > 0 and minusculas(v[j].fabricante) == minusculas(v[i].fabricante)) {
                primeiraVez = primeiraVez and j >= i;
                total++;
            }
        }
        if (primeiraVez) {
            imprimirColuna("    " + v[i].fabricante, 30);
            imprimirNumero(total, 4);
            exibidos++;
            if (exibidos % 2 == 0)
                cout << endl;
            else
                cout << "    ";
        }
    }
    if (exibidos % 2 != 0)
        cout << endl;
}

// ---------- Programa principal ----------
void exibirMenu (telefone *v, int quantidade, int capacidade, bool pendente) {
    int ativos = contarAtivos(v, quantidade);
    imprimirTitulo("CADASTRO DE TELEFONES E SMARTPHONES");
    cout << "  Ativos: " << ativos << "   Removidos: " << quantidade - ativos
         << "   Vetor: " << quantidade << " de " << capacidade << " posicoes ocupadas" << endl;
    if (pendente)
        cout << "  * Ha alteracoes que ainda nao foram gravadas no arquivo." << endl;
    desenharLinha('-');
    cout << "  [1] Mostrar todos os telefones       [6] Remover telefone" << endl;
    cout << "  [2] Mostrar um trecho do cadastro    [7] Restaurar telefone removido" << endl;
    cout << "  [3] Buscar telefone                  [8] Estatisticas do cadastro" << endl;
    cout << "  [4] Inserir novo telefone            [9] Gravar alteracoes no arquivo" << endl;
    cout << "  [5] Alterar dados de um telefone     [0] Sair" << endl;
    desenharLinha('-');
}
int main () {
    int quantidade, capacidade, proximoId, opcao;
    bool pendente = false;
    telefone *telefones = carregarArquivo(quantidade, capacidade, proximoId);
    pausar();
    do {
        exibirMenu(telefones, quantidade, capacidade, pendente);
        opcao = lerInteiro("Escolha uma opcao: ", 0, 9, false, 0);
        switch (opcao) {
            case 1:
                mostrarCadastro(telefones, quantidade, false);
                break;
            case 2:
                mostrarCadastro(telefones, quantidade, true);
                break;
            case 3:
                menuBusca(telefones, quantidade);
                break;
            case 4:
                telefones = inserirTelefone(telefones, quantidade, capacidade, proximoId, pendente);
                break;
            case 5:
                alterarTelefone(telefones, quantidade, pendente);
                break;
            case 6:
                removerTelefone(telefones, quantidade, pendente);
                break;
            case 7:
                restaurarTelefone(telefones, quantidade);
                break;
            case 8:
                mostrarEstatisticas(telefones, quantidade, capacidade, proximoId);
                break;
            case 9:
                gravarArquivo(telefones, quantidade, pendente);
                break;
            case 0:
                if (pendente and confirmar("Ha alteracoes nao gravadas. Deseja grava-las antes de sair? (S/N): "))
                    gravarArquivo(telefones, quantidade, pendente);
                break;
        }
        if (opcao != 0)
            pausar();
    } while (opcao != 0);
    delete[] telefones;
    cout << endl << "Programa encerrado." << endl;
    return 0;
}
