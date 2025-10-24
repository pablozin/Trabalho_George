#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  AGUARDANDO_AVALIACAO,
  EM_REPARO,
  FINALIZADO,
  ENTREGUE,
} Status;

struct Data {
  int dia;
  int mes;
  int ano;
};

struct Cliente {
  char nome[31];
  char cpf[12];
  char telefone[15];
};

struct Carro {
  char placa[8];
  char modelo[21];
  unsigned int ano;
  struct Cliente *dono;
};

struct Ordem {
  unsigned int id;
  struct Carro *veiculo;
  struct Data data_entrada;
  char descricao[101];
  Status status;
};

struct Cliente **clientes = NULL;
int num_clientes = 0;
int cap_clientes = 0;

struct Carro **carros = NULL;
int num_carros = 0;
int cap_carros = 0;

struct Ordem **ordens = NULL;
int num_ordens = 0;
int cap_ordens = 0;
unsigned int proximo_id_ordem = 1;

// uteis (falta add string para maiuscula)
void limparBufferEntrada();
void stringParaMaiuscula(char *str);
const char *statusParaString(Status s);
int validarNome(const char *nome);
int validarCPF(const char *cpf);
int validarTelefone(const char *telefone);
int validarData(int dia, int mes, int ano);

// busca
struct Cliente *buscarClientePorCPF(const char *cpf);
struct Carro *buscarVeiculoPorPlaca(const char *placa);

// carregar e salvar
void salvarDados();
void carregarDados();

// gerenciamento de clientes
void cadastrarCliente();
void removerCliente();
void atualizarCliente();

// gerenciamento de veículos
void cadastrarVeiculo();
void removerVeiculo();
void atualizarVeiculo();

// gerenciar
void abrirOrdem();
void atualizarStatusOrdem();

// relatórios
void relatorioHistoricoVeiculo();
void relatorioOrdensPorData();
void relatorioVeiculosPorCliente();
void relatorioOrdensPorStatus();
void relatorioClientesRecorrentes();

// memória
void liberarTodaMemoria();

// menus
void menuPrincipal();
void menuClientes();
void menuVeiculos();
void menuOrdens();
void menuRelatorios();

int main() {
  carregarDados();
  menuPrincipal();
  salvarDados();
  liberarTodaMemoria();
  return 0;
}

// menus
void menuPrincipal() {
  int opcao;
  do {
    printf("\nSISTEMA DA OFICINA SIMAS TURBO\n");
    printf("1- Gerenciar Clientes\n");
    printf("2- Gerenciar Veiculos\n");
    printf("3- Gerenciar Ordens de Servico\n");
    printf("4- Gerar Relatorios\n");
    printf("5- Sair e Salvar\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    limparBufferEntrada();

    switch (opcao) {
    case 1:
      menuClientes();
      break;
    case 2:
      menuVeiculos();
      break;
    case 3:
      menuOrdens();
      break;
    case 4:
      menuRelatorios();
      break;
    case 5:
      printf("Salvando e saindo...\n");
      break;
    default:
      printf("Opcao invalida!\n");
      break;
    }
  } while (opcao != 5);
}

void menuClientes() {
  int opcao;
  printf("\nGERENCIAMENTO DE CLIENTES\n");
  printf("1- Cadastrar cliente\n");
  printf("2- Atualizar cliente existente\n");
  printf("3- Remover cliente\n");
  printf("4- Voltar\n");
  printf("Escolha uma opcao: ");
  scanf("%d", &opcao);
  limparBufferEntrada();

  switch (opcao) {
  case 1:
    cadastrarCliente();
    break;
  case 2:
    atualizarCliente();
    break;
  case 3:
    removerCliente();
    break;
  case 4:
    break;
  default:
    printf("Opcao invalida!\n");
    break;
  }
}

void menuVeiculos() {
  int opcao;
  printf("\nGERENCIAMENTO DE VEICULOS\n");
  printf("1- Cadastrar veiculo\n");
  printf("2- Atualizar veiculo existente\n");
  printf("3- Remover veiculo\n");
  printf("4- Voltar\n");
  printf("Escolha uma opcao: ");
  scanf("%d", &opcao);
  limparBufferEntrada();

  switch (opcao) {
  case 1:
    cadastrarVeiculo();
    break;
  case 2:
    atualizarVeiculo();
    break;
  case 3:
    removerVeiculo();
    break;
  case 4:
    break;
  default:
    printf("Opcao invalida\n");
    break;
  }
}

void menuOrdens() {
  int opcao;
  printf("\nORDENS DE SERVIÇO\n");
  printf("1- Abrir nova ordem\n");
  printf("2- Atualizar status da ordem\n");
  printf("3- Voltar\n");
  printf("Escolha uma opcao: ");
  scanf("%d", &opcao);
  limparBufferEntrada();

  switch (opcao) {
  case 1:
    abrirOrdem();
    break;
  case 2:
    atualizarStatusOrdem();
    break;
  case 3:
    break;
  default:
    printf("Opcao invalida\n");
    break;
  }
}

void menuRelatorios() {
  int opcao;
  printf("\nRELATORIOS\n");
  printf("1- Historico de servicos de um veiculo\n");
  printf("2- Ordens de servico por data\n");
  printf("3- Veiculos de um cliente\n");
  printf("4- Ordens de servico por status\n");
  printf("5- Clientes recorrentes\n");
  printf("6- Voltar\n");
  printf("Escolha uma opcao: ");
  scanf("%d", &opcao);
  limparBufferEntrada();

  switch (opcao) {
  case 1:
    relatorioHistoricoVeiculo();
    break;
  case 2:
    relatorioOrdensPorData();
    break;
  case 3:
    relatorioVeiculosPorCliente();
    break;
  case 4:
    relatorioOrdensPorStatus();
    break;
  case 5:
    relatorioClientesRecorrentes();
    break;
  case 6:
    break;
  default:
    printf("Opcao invalida\n");
    break;
  }
}

void limparBufferEntrada() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

// funcao ToUpper precisa do ctype
void stringParaMaiuscula(char *str) {
  for (int i = 0; str[i]; i++) {
    str[i] = toupper(str[i]);
  }
}

const char *statusParaString(Status s) {
  switch (s) {
  case AGUARDANDO_AVALIACAO:
    return "Aguardando avaliacao";
  case EM_REPARO:
    return "Em reparo";
  case FINALIZADO:
    return "Finalizado";
  case ENTREGUE:
    return "Entregue";
  default:
    return "Desconhecido";
  }
}

int validarNome(const char *nome) {
  for (int i = 0; nome[i] != '\0'; i++) {
    if (!isalpha(nome[i]) && !isspace(nome[i])) {
      return 0;
    }
  }
  return 1;
}

// validação do CPF
int validarCPF(const char *cpf) {
  if (strlen(cpf) != 11) {
    return 0;
  }
  for (int i = 0; i < 11; i++) {
    if (!isdigit(cpf[i])) {
      return 0;
    }
  }
  return 1;
}

// Validadção da estrutura do numero(xx9xxxxxxxx)
int validarTelefone(const char *telefone) {
  if (strlen(telefone) != 11) {
    return 0;
  }
  for (int i = 0; i < 11; i++) {
    if (!isdigit(telefone[i])) {
      return 0;
    }
  }
  if (telefone[2] != '9') {
    return 0;
  }
  return 1;
}

// verifica o ano e o mês
int validarData(int dia, int mes, int ano) {
  if (ano < 1999 || ano > 2026 || mes < 1 || mes > 12) {
    return 0;
  }
  int diasNoMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
    diasNoMes[2] = 29;
  }

  if (dia < 1 || dia > diasNoMes[mes]) {
    return 0; // dia invalido
  }

  return 1; // dia valida
}

struct Cliente *buscarClientePorCPF(const char *cpf) {
  for (int i = 0; i < num_clientes; i++) {
    if (strcmp(clientes[i]->cpf, cpf) == 0) {
      return clientes[i];
    }
  }
  return NULL;
}

struct Carro *buscarVeiculoPorPlaca(const char *placa) {
  char placaMaiuscula[8];
  strcpy(placaMaiuscula, placa);
  stringParaMaiuscula(placaMaiuscula);

  for (int i = 0; i < num_carros; i++) {
    if (strcmp(carros[i]->placa, placaMaiuscula) == 0) {
      return carros[i];
    }
  }
  return NULL;
}

void cadastrarCliente() {
  if (num_clientes >= cap_clientes) {
    cap_clientes = (cap_clientes == 0) ? 10 : cap_clientes * 2;
    clientes = realloc(clientes, cap_clientes * sizeof(struct Cliente *));
    if (!clientes) {
      printf("Erro critico de alocacao de memoria!\n");
      exit(1);
    }
  }

  struct Cliente *novo = malloc(sizeof(struct Cliente));
  if (!novo) {
    printf("Falha ao alocar memoria para novo cliente!\n");
    return;
  }

  // verificação do CPF
  do {
    printf("Digite o CPF (11 digitos numericos, sem ponto ou traco): ");
    scanf("%11s", novo->cpf);
    limparBufferEntrada();
    if (!validarCPF(novo->cpf)) {
      printf("Erro: CPF invalido! O CPF deve conter exatamente 11 digitos "
             "numericos.\n");
    } else if (buscarClientePorCPF(novo->cpf)) {
      printf("Erro: CPF ja cadastrado!\n");
      strcpy(novo->cpf, "");
    }
  } while (!validarCPF(novo->cpf) || buscarClientePorCPF(novo->cpf));

  // validação do nome
  do {
    printf("Digite o nome (apenas letras e espacos): ");
    scanf(" %30[^\n]", novo->nome);
    limparBufferEntrada();
    if (!validarNome(novo->nome)) {
      printf("Erro: Nome invalido! Use apenas letras e espacos.\n");
    }
  } while (!validarNome(novo->nome));

  // validação do telefone
  do {
    printf("Digite o telefone (Formato: DDD9XXXXXXXX - 11 digitos): ");
    scanf(" %14s", novo->telefone);
    limparBufferEntrada();
    if (!validarTelefone(novo->telefone)) {
      printf("Erro: Telefone invalido! Deve seguir o formato com 11 digitos "
             "(DDD9XXXXXXXX).\n");
    }
  } while (!validarTelefone(novo->telefone));

  clientes[num_clientes++] = novo;
  printf("Cliente cadastrado com sucesso!\n");
}

void atualizarCliente() {
  char cpf[12];
  printf("Digite o CPF do cliente a ser atualizado(sem ponto): ");
  scanf("%11s", cpf);
  limparBufferEntrada();

  struct Cliente *cliente = buscarClientePorCPF(cpf);
  if (!cliente) {
    printf("Cliente nao encontrado\n");
    return;
  }

  // validação do novo nome
  do {
    printf("Digite o novo nome (atual: %s): ", cliente->nome);
    scanf(" %30[^\n]", cliente->nome);
    limparBufferEntrada();
    if (!validarNome(cliente->nome)) {
      printf("Erro: Nome invalido! Use apenas letras e espacos.\n");
    }
  } while (!validarNome(cliente->nome));

  // validação do novo telefone
  do {
    printf("Digite o novo telefone (atual: %s): ", cliente->telefone);
    scanf(" %14s", cliente->telefone);
    limparBufferEntrada();
    if (!validarTelefone(cliente->telefone)) {
      printf("Erro: Telefone invalido! Deve seguir o formato com 11 digitos "
             "(DDD9XXXXXXXX).\n");
    }
  } while (!validarTelefone(cliente->telefone));

  printf("Cliente atualizado com sucesso!\n");
}

void removerCliente() {
  char cpf[12];
  printf("Digite o CPF do cliente a ser removido: ");
  scanf("%11s", cpf);
  limparBufferEntrada();

  int indice = -1;
  for (int i = 0; i < num_clientes; i++) {
    if (strcmp(clientes[i]->cpf, cpf) == 0) {
      indice = i;
      break;
    }
  }

  if (indice == -1) {
    printf("Cliente nao encontrado!\n");
    return;
  }

  for (int i = 0; i < num_carros; i++) {
    if (carros[i]->dono == clientes[indice]) {
      printf(
          "Erro: Cliente possui veiculos cadastrados. Remova-os primeiro.\n");
      return;
    }
  }

  free(clientes[indice]);
  for (int i = indice; i < num_clientes - 1; i++) {
    clientes[i] = clientes[i + 1];
  }
  num_clientes--;
  printf("Cliente removido com sucesso!\n");
}

// gerenciamento de veiculos
void cadastrarVeiculo() {
  if (num_clientes == 0) {
    printf("Nao ha clientes cadastrados. Cadastre um cliente primeiro.\n");
    return;
  }

  if (num_carros >= cap_carros) {
    cap_carros = (cap_carros == 0) ? 10 : cap_carros * 2;
    carros = realloc(carros, cap_carros * sizeof(struct Carro *));
    if (!carros) {
      printf("Erro critico de alocacao de memoria!\n");
      exit(1);
    }
  }

  struct Carro *novo = malloc(sizeof(struct Carro));
  if (!novo) {
    printf("Falha ao alocar memoria para novo veiculo!\n");
    return;
  }

  printf("Digite a placa do veiculo: ");
  scanf("%7s", novo->placa);
  limparBufferEntrada();
  stringParaMaiuscula(novo->placa);

  if (buscarVeiculoPorPlaca(novo->placa)) {
    printf("Erro: Placa ja cadastrada!\n");
    free(novo);
    return;
  }

  printf("Digite o modelo: ");
  scanf(" %20[^\n]", novo->modelo);
  limparBufferEntrada();
  printf("Digite o ano: ");
  scanf("%u", &novo->ano);
  limparBufferEntrada();

  char cpf_dono[12];
  struct Cliente *dono = NULL;
  do {
    printf("Digite o CPF do proprietario: ");
    scanf("%11s", cpf_dono);
    limparBufferEntrada();
    dono = buscarClientePorCPF(cpf_dono);
    if (!dono)
      printf("CPF nao encontrado. Tente novamente.\n");
  } while (!dono);

  novo->dono = dono;
  carros[num_carros++] = novo;
  printf("Veiculo cadastrado com sucesso!\n");
}

void atualizarVeiculo() {
  char placa[8];
  printf("Digite a placa do veiculo a ser atualizado: ");
  scanf("%7s", placa);
  limparBufferEntrada();

  struct Carro *carro = buscarVeiculoPorPlaca(placa);
  if (!carro) {
    printf("Veiculo nao encontrado!\n");
    return;
  }

  printf("Digite o novo modelo (atual: %s): ", carro->modelo);
  scanf(" %20[^\n]", carro->modelo);
  limparBufferEntrada();
  printf("Digite o novo ano (atual: %u): ", carro->ano);
  scanf("%u", &carro->ano);
  limparBufferEntrada();
  printf("Veiculo atualizado com sucesso!\n");
}

void removerVeiculo() {
  char placa[8];
  printf("Digite a placa do veiculo a ser removido: ");
  scanf("%7s", placa);
  limparBufferEntrada();
  stringParaMaiuscula(placa);

  int indice = -1;
  for (int i = 0; i < num_carros; i++) {
    if (strcmp(carros[i]->placa, placa) == 0) {
      indice = i;
      break;
    }
  }

  if (indice == -1) {
    printf("Veiculo nao encontrado!\n");
    return;
  }

  for (int i = 0; i < num_ordens; i++) {
    if (ordens[i]->veiculo == carros[indice]) {
      printf("Erro: Veiculo possui ordens de servico ativas. Nao pode ser "
             "removido.\n");
      return;
    }
  }

  free(carros[indice]);
  for (int i = indice; i < num_carros - 1; i++) {
    carros[i] = carros[i + 1];
  }
  num_carros--;
  printf("Veiculo removido com sucesso!\n");
}

// gerenciamento da ordem de serviço

void abrirOrdem() {
  if (num_carros == 0) {
    printf("Nao ha veiculos cadastrados. Cadastre um veiculo primeiro.\n");
    return;
  }

  if (num_ordens >= cap_ordens) {
    cap_ordens = (cap_ordens == 0) ? 10 : cap_ordens * 2;
    ordens = realloc(ordens, cap_ordens * sizeof(struct Ordem *));
    if (!ordens) {
      printf("Erro critico de alocacao de memoria!\n");
      exit(1);
    }
  }

  struct Ordem *nova = malloc(sizeof(struct Ordem));
  if (!nova) {
    printf("Falha ao alocar memoria para nova ordem!\n");
    return;
  }

  char placa_veiculo[8];
  struct Carro *veiculo = NULL;
  do {
    printf("Digite a placa do veiculo: ");
    scanf("%7s", placa_veiculo);
    limparBufferEntrada();
    veiculo = buscarVeiculoPorPlaca(placa_veiculo);
    if (!veiculo)
      printf("Veiculo nao encontrado. Tente novamente.\n");
  } while (!veiculo);

  nova->veiculo = veiculo;

  do {
    printf("Digite a data de entrada (DD MM AAAA): ");
    scanf("%d %d %d", &nova->data_entrada.dia, &nova->data_entrada.mes,
          &nova->data_entrada.ano);
    limparBufferEntrada();

    if (!validarData(nova->data_entrada.dia, nova->data_entrada.mes,
                     nova->data_entrada.ano)) {
      printf("Erro: Data invalida! Por favor, insira uma data real (ex: 25 10 "
             "2024).\n");
    }
  } while (!validarData(nova->data_entrada.dia, nova->data_entrada.mes,
                        nova->data_entrada.ano));

  printf("Digite a descricao do problema/servico: ");
  scanf(" %100[^\n]", nova->descricao);
  limparBufferEntrada();

  nova->id = proximo_id_ordem++;
  nova->status = AGUARDANDO_AVALIACAO;
  ordens[num_ordens++] = nova;
  printf("Ordem de Servico #%u aberta com sucesso!\n", nova->id);
}

void atualizarStatusOrdem() {
  if (num_ordens == 0) {
    printf("Nenhuma ordem de servico cadastrada.\n");
    return;
  }

  unsigned int id;
  printf("Digite o ID da Ordem de Servico: ");
  scanf("%u", &id);
  limparBufferEntrada();

  struct Ordem *ordem = NULL;
  for (int i = 0; i < num_ordens; i++) {
    if (ordens[i]->id == id) {
      ordem = ordens[i];
      break;
    }
  }

  if (!ordem) {
    printf("Ordem de Servico nao encontrada!\n");
    return;
  }

  printf("Status atual: %s\n", statusParaString(ordem->status));
  printf("Selecione o novo status (0-AGUARDANDO, 1-EM REPARO, 2-FINALIZADO, "
         "3-ENTREGUE): ");
  int novo_status;
  scanf("%d", &novo_status);
  limparBufferEntrada();

  if (novo_status >= 0 && novo_status <= 3) {
    ordem->status = (Status)novo_status;
    printf("Status atualizado com sucesso!\n");
  } else {
    printf("Opcao de status invalida!\n");
  }
}

// parte do relatorio

void relatorioHistoricoVeiculo() {
  char placa[8];
  printf("Digite a placa do veiculo para gerar o historico: ");
  scanf("%7s", placa);
  limparBufferEntrada();

  struct Carro *veiculo = buscarVeiculoPorPlaca(placa);
  if (!veiculo) {
    printf("Veiculo nao encontrado.\n");
    return;
  }

  FILE *arq = fopen("relatorio_historico_veiculo.txt", "w");
  if (!arq) {
    printf("Erro ao criar arquivo de relatorio.\n");
    return;
  }

  fprintf(arq, "HISTORICO DO VEICULO\n");
  fprintf(arq, "Placa: %s | Modelo: %s | Ano: %u\n", veiculo->placa,
          veiculo->modelo, veiculo->ano);
  fprintf(arq, "Proprietario: %s (CPF: %s)\n", veiculo->dono->nome,
          veiculo->dono->cpf);
  fprintf(arq, "--------------------------------\n\n");

  int count = 0;
  for (int i = 0; i < num_ordens; i++) {
    if (ordens[i]->veiculo == veiculo) {
      fprintf(arq, "OS ID: %u | Data: %02d/%02d/%d | Status: %s\n",
              ordens[i]->id, ordens[i]->data_entrada.dia,
              ordens[i]->data_entrada.mes, ordens[i]->data_entrada.ano,
              statusParaString(ordens[i]->status));
      fprintf(arq, "Descricao: %s\n\n", ordens[i]->descricao);
      count++;
    }
  }
  if (count == 0)
    fprintf(arq, "Nenhum servico encontrado para este veiculo.\n");

  fclose(arq);
  printf("Relatorio 'relatorio_historico_veiculo.txt' gerado com sucesso.\n");
}

void relatorioOrdensPorData() {
  struct Data data_busca;
  printf("Digite a data para busca (DD MM AAAA): ");
  scanf("%d %d %d", &data_busca.dia, &data_busca.mes, &data_busca.ano);
  limparBufferEntrada();

  FILE *arq = fopen("relatorio_ordens_data.txt", "w");
  if (!arq) {
    printf("Erro ao criar arquivo de relatorio.\n");
    return;
  }

  fprintf(arq, "ORDENS DE SERVICO EM %02d/%02d/%d\n\n", data_busca.dia,
          data_busca.mes, data_busca.ano);
  int count = 0;
  for (int i = 0; i < num_ordens; i++) {
    if (ordens[i]->data_entrada.dia == data_busca.dia &&
        ordens[i]->data_entrada.mes == data_busca.mes &&
        ordens[i]->data_entrada.ano == data_busca.ano) {
      fprintf(arq, "OS ID: %u | Placa: %s | Cliente: %s | Status: %s\n",
              ordens[i]->id, ordens[i]->veiculo->placa,
              ordens[i]->veiculo->dono->nome,
              statusParaString(ordens[i]->status));
      count++;
    }
  }
  if (count == 0)
    fprintf(arq, "Nenhuma ordem de servico encontrada para esta data.\n");

  fclose(arq);
  printf("Relatorio 'relatorio_ordens_data.txt' gerado com sucesso.\n");
}

void relatorioVeiculosPorCliente() {
  char cpf[12];
  printf("Digite o CPF do cliente: ");
  scanf("%11s", cpf);
  limparBufferEntrada();

  struct Cliente *cliente = buscarClientePorCPF(cpf);
  if (!cliente) {
    printf("Cliente nao encontrado.\n");
    return;
  }

  FILE *arq = fopen("relatorio_veiculos_cliente.txt", "w");
  if (!arq) {
    printf("Erro ao criar arquivo de relatorio.\n");
    return;
  }

  fprintf(arq, "VEICULOS DO CLIENTE: %s\n\n", cliente->nome);
  int count = 0;
  for (int i = 0; i < num_carros; i++) {
    if (carros[i]->dono == cliente) {
      fprintf(arq, "Placa: %s | Modelo: %s | Ano: %u\n", carros[i]->placa,
              carros[i]->modelo, carros[i]->ano);
      count++;
    }
  }
  if (count == 0)
    fprintf(arq, "Nenhum veiculo cadastrado para este cliente.\n");

  fclose(arq);
  printf("Relatorio 'relatorio_veiculos_cliente.txt' gerado com sucesso.\n");
}

void relatorioOrdensPorStatus() {
  printf("Selecione o status (0-AGUARDANDO, 1-EM REPARO, 2-FINALIZADO, "
         "3-ENTREGUE): ");
  int status_int;
  scanf("%d", &status_int);
  limparBufferEntrada();

  if (status_int < 0 || status_int > 3) {
    printf("Status invalido.\n");
    return;
  }
  Status status_busca = (Status)status_int;

  FILE *arq = fopen("relatorio_ordens_status.txt", "w");
  if (!arq) {
    printf("Erro ao criar arquivo de relatorio.\n");
    return;
  }

  fprintf(arq, "ORDENS COM STATUS: %s\n\n", statusParaString(status_busca));
  int count = 0;
  for (int i = 0; i < num_ordens; i++) {
    if (ordens[i]->status == status_busca) {
      fprintf(arq, "OS ID: %u | Placa: %s | Cliente: %s | Data: %02d/%02d/%d\n",
              ordens[i]->id, ordens[i]->veiculo->placa,
              ordens[i]->veiculo->dono->nome, ordens[i]->data_entrada.dia,
              ordens[i]->data_entrada.mes, ordens[i]->data_entrada.ano);
      count++;
    }
  }
  if (count == 0)
    fprintf(arq, "Nenhuma ordem encontrada com este status.\n");

  fclose(arq);
  printf("Relatorio 'relatorio_ordens_status.txt' gerado com sucesso.\n");
}

struct ClienteContador {
  char cpf[12];
  int contagem;
};

void relatorioClientesRecorrentes() {
  if (num_ordens == 0) {
    printf("Nenhuma ordem de servico para gerar o relatorio.\n");
    return;
  }

  struct ClienteContador contadores[num_clientes];
  for (int i = 0; i < num_clientes; i++) {
    strcpy(contadores[i].cpf, clientes[i]->cpf);
    contadores[i].contagem = 0;
  }

  for (int i = 0; i < num_ordens; i++) {
    for (int j = 0; j < num_clientes; j++) {
      if (strcmp(ordens[i]->veiculo->dono->cpf, contadores[j].cpf) == 0) {
        contadores[j].contagem++;
        break;
      }
    }
  }

  for (int i = 0; i < num_clientes - 1; i++) {
    for (int j = 0; j < num_clientes - i - 1; j++) {
      if (contadores[j].contagem < contadores[j + 1].contagem) {
        struct ClienteContador temp = contadores[j];
        contadores[j] = contadores[j + 1];
        contadores[j + 1] = temp;
      }
    }
  }

  FILE *arq = fopen("relatorio_clientes_recorrentes.txt", "w");
  if (!arq) {
    printf("Erro ao criar arquivo de relatorio.\n");
    return;
  }

  fprintf(arq, "CLIENTES MAIS RECORRENTES\n\n");
  for (int i = 0; i < num_clientes; i++) {
    if (contadores[i].contagem > 0) {
      struct Cliente *c = buscarClientePorCPF(contadores[i].cpf);
      fprintf(arq, "Cliente: %-30s | CPF: %s | Ordens de Servico: %d\n",
              c->nome, c->cpf, contadores[i].contagem);
    }
  }

  fclose(arq);
  printf(
      "Relatorio 'relatorio_clientes_recorrentes.txt' gerado com sucesso.\n");
}

void salvarDados() {
  FILE *f_cli = fopen("clientes.dat", "wb");
  if (f_cli) {
    fwrite(&num_clientes, sizeof(int), 1, f_cli);
    for (int i = 0; i < num_clientes; i++) {
      fwrite(clientes[i], sizeof(struct Cliente), 1, f_cli);
    }
    fclose(f_cli);
  }

  FILE *f_car = fopen("carros.dat", "wb");
  if (f_car) {
    fwrite(&num_carros, sizeof(int), 1, f_car);
    for (int i = 0; i < num_carros; i++) {
      fwrite(carros[i], sizeof(struct Carro) - sizeof(struct Cliente *), 1,
             f_car);
      fwrite(carros[i]->dono->cpf, sizeof(char), 12, f_car);
    }
    fclose(f_car);
  }

  FILE *f_ord = fopen("ordens.dat", "wb");
  if (f_ord) {
    fwrite(&num_ordens, sizeof(int), 1, f_ord);
    fwrite(&proximo_id_ordem, sizeof(unsigned int), 1, f_ord);
    for (int i = 0; i < num_ordens; i++) {
      fwrite(ordens[i], sizeof(struct Ordem) - sizeof(struct Carro *), 1,
             f_ord);
      fwrite(ordens[i]->veiculo->placa, sizeof(char), 8, f_ord);
    }
    fclose(f_ord);
  }
}

void carregarDados() {
  FILE *f_cli = fopen("clientes.dat", "rb");
  if (f_cli) {
    fread(&num_clientes, sizeof(int), 1, f_cli);
    cap_clientes = num_clientes > 0 ? num_clientes : 10;
    clientes = malloc(cap_clientes * sizeof(struct Cliente *));
    for (int i = 0; i < num_clientes; i++) {
      clientes[i] = malloc(sizeof(struct Cliente));
      fread(clientes[i], sizeof(struct Cliente), 1, f_cli);
    }
    fclose(f_cli);
  }

  FILE *f_car = fopen("carros.dat", "rb");
  if (f_car) {
    fread(&num_carros, sizeof(int), 1, f_car);
    cap_carros = num_carros > 0 ? num_carros : 10;
    carros = malloc(cap_carros * sizeof(struct Carro *));
    for (int i = 0; i < num_carros; i++) {
      carros[i] = malloc(sizeof(struct Carro));
      char cpf_dono[12];
      fread(carros[i], sizeof(struct Carro) - sizeof(struct Cliente *), 1,
            f_car);
      fread(cpf_dono, sizeof(char), 12, f_car);
      carros[i]->dono = buscarClientePorCPF(cpf_dono);
    }
    fclose(f_car);
  }

  FILE *f_ord = fopen("ordens.dat", "rb");
  if (f_ord) {
    fread(&num_ordens, sizeof(int), 1, f_ord);
    fread(&proximo_id_ordem, sizeof(unsigned int), 1, f_ord);
    cap_ordens = num_ordens > 0 ? num_ordens : 10;
    ordens = malloc(cap_ordens * sizeof(struct Ordem *));
    for (int i = 0; i < num_ordens; i++) {
      ordens[i] = malloc(sizeof(struct Ordem));
      char placa_veiculo[8];
      fread(ordens[i], sizeof(struct Ordem) - sizeof(struct Carro *), 1, f_ord);
      fread(placa_veiculo, sizeof(char), 8, f_ord);
      ordens[i]->veiculo = buscarVeiculoPorPlaca(placa_veiculo);
    }
    fclose(f_ord);
  }
  printf("Dados carregados.\n");
}

void liberarTodaMemoria() {
  for (int i = 0; i < num_clientes; i++)
    free(clientes[i]);
  free(clientes);

  for (int i = 0; i < num_carros; i++)
    free(carros[i]);
  free(carros);

  for (int i = 0; i < num_ordens; i++)
    free(ordens[i]);
  free(ordens);
  printf("Memoria liberada.\n");
}
