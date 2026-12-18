# Projeto Prático 1 — Cadastro de Telefones e Smartphones

Sistema de cadastro em arquivo-texto feito em C++ para a disciplina Programação de
Computadores I (UFPA, 2026.4). Permite listar, buscar, inserir, alterar, remover e
restaurar registros de telefones, do telefone a manivela de 1892 aos smartphones atuais.

**Equipe:** Daniel Rond de Jesus dos Santos, Luiz Pedro de Araújo Amorim e Murillo Braga dos Santos.

## Como compilar e executar

```bash
cd projeto-pratico-cadastro-telefones
g++ -Wall -std=c++17 cadastro_telefones.cpp -o cadastro_telefones
./cadastro_telefones
```

O programa lê e grava `telefones.csv` na pasta em que é executado.

## Base de dados

Arquivo [`telefones.csv`](telefones.csv), com 123 registros. A primeira linha, iniciada
por `#`, é um cabeçalho; cada linha seguinte é um registro com cinco campos separados
por ponto e vírgula, nesta ordem:

| # | Campo | Tipo | Exemplo |
|---|-------|------|---------|
| 1 | identificador | inteiro | `13` |
| 2 | nome ou código | texto com espaços | `DynaTAC 8000X` |
| 3 | fabricante | texto com espaços | `Motorola` |
| 4 | ano de criação | inteiro (1876–2026) | `1983` |
| 5 | descrição | texto com espaços | `Primeiro celular portátil comercial, apelidado de tijolão.` |

```text
# identificador;nome ou código;fabricante;ano de criação;descrição
1;Skeleton;Ericsson;1892;Telefone de mesa a manivela com estrutura metálica aparente.
```

## Funcionalidades

Menu principal:

| Opção | Ação |
|-------|------|
| 1 | Mostrar todos os telefones (paginado, 10 por página) |
| 2 | Mostrar um trecho do cadastro (do item *i* ao item *j*) |
| 3 | Buscar telefone |
| 4 | Inserir novo telefone (no final do vetor) |
| 5 | Alterar dados de um telefone |
| 6 | Remover telefone (remoção lógica) |
| 7 | Restaurar telefone removido |
| 8 | Estatísticas do cadastro |
| 9 | Gravar alterações no arquivo |
| 0 | Sair (pergunta se deve gravar alterações pendentes) |

Buscas disponíveis, cada uma em seu próprio subprograma:

- por identificador;
- por nome ou código (completo ou parte dele);
- por fabricante;
- por intervalo de ano de criação;
- por palavra-chave na descrição.

As buscas por texto não diferenciam maiúsculas de minúsculas.

## Como o programa funciona

- **Vetor dinâmico de registros:** os dados são carregados em um vetor de `struct telefone`
  alocado com `new`, com capacidade inicial de 40 posições. Quando enche, um novo vetor
  com 10 posições a mais é alocado, os dados são copiados e o antigo é liberado com `delete []`.
- **Remoção lógica:** remover um telefone torna seu identificador negativo. O registro
  continua no vetor (e pode ser restaurado) até a próxima gravação, quando é descartado
  e o vetor é compactado.
- **Gravação:** a opção 9 reescreve o arquivo apenas com os registros ativos. Ao sair com
  alterações pendentes, o programa pergunta se deve gravá-las.
- **Validação de entrada:** leituras de números e textos são validadas (faixas de valores,
  tamanho máximo, campos vazios), e o separador `;` não é aceito dentro dos textos.

## Requisitos atendidos (enunciado do projeto)

- [x] Dados armazenados em arquivo-texto, com leitura e gravação
- [x] Vetor alocado dinamicamente com capacidade inicial 40, redimensionado de 10 em 10
- [x] Inserção no final do vetor
- [x] Remoção lógica, com remoção definitiva ao gravar
- [x] Opção para gravar as alterações antes de sair
- [x] Busca por pelo menos dois campos, um subprograma por campo
- [x] Exibição do arquivo inteiro ou de um trecho, na ordem armazenada
- [x] Base com pelo menos 50 itens (123 cadastrados)
- [x] Sem `goto`, `vector`, `sort()`; `break` apenas em `switch`
