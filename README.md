# Sistema de Gerenciamento de Veículos

Projeto desenvolvido em linguagem C para cadastrar e gerenciar veículos de uma concessionária. O sistema oferece um menu de opções para incluir, consultar, atualizar, excluir e listar os veículos cadastrados.

Os registros são armazenados em um arquivo binário chamado `veiculos.dat`. Assim, os dados permanecem salvos quando o programa é encerrado e podem ser consultados na próxima execução.

## Funcionalidades

- **Cadastrar veículo:** adiciona um veículo usando um código de identificação.
- **Consultar veículo:** procura um veículo pelo código.
- **Atualizar veículo:** altera os dados de um veículo cadastrado.
- **Excluir veículo:** remove um veículo pelo código.
- **Listar veículos:** exibe todos os veículos cadastrados.
- **Sair:** encerra o programa.

O sistema também impede o cadastro de dois veículos com o mesmo código.

## Informações cadastradas

Para cada veículo, o programa registra:

- Código
- Marca e modelo
- Placa
- Ano
- Cor
- Quilometragem
- Preço
- Situação, como disponível ou vendido
- Nome e telefone do proprietário

## Conteúdos de programação utilizados

O projeto utiliza conceitos estudados na disciplina de Algoritmos e Estrutura de Dados I:

- Linguagem C
- Variáveis compostas homogêneas e heterogêneas
- Estruturas (`struct`), incluindo estruturas aninhadas
- Funções com e sem parâmetros
- Manipulação de arquivos
- Operações de inclusão, consulta, atualização, exclusão e listagem

## Como compilar e executar

É necessário ter um compilador C, como o GCC, instalado no computador. Abra um terminal na pasta do projeto e compile o arquivo:

```bash
gcc main.c -o concessionaria
