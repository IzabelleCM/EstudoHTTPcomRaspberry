#include <stdio.h>
#include <string.h> // Necessário para strstr() e strncpy()
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h" // Biblioteca para o Wi-Fi
#include "lwip/tcp.h"        // Biblioteca para o TCP/IP

#define led 12

// Configurações do Wi-Fi
#define WIFI_SSID "SuaRede"  // SUBSTITUA PELO NOME DA SUA REDE WI-FI
#define WIFI_PASS "SuaSenha"       // SUBSTITUA PELA SENHA DA SUA REDE WI-FI

// Gerencia a conexão TCP do cliente e armazenar o IP do servidor 
struct tcp_pcb *tcp_client_pcb; 
ip_addr_t server_ip;
// A linha struct tcp_pcb *tcp_client_pcb; declara um ponteiro para a estrutura que gerencia a conexão TCP do lado do cliente, controlando o envio, recebimento de dados e o estado da conexão.
// Já a linha ip_addr_t server_ip; declara uma variável que armazena o endereço IP do servidor com o qual o cliente irá se conectar. Ambas são utilizadas em conjunto para estabelecer e gerenciar uma comunicação TCP em aplicações com a pilha lwIP.

bool estadoBotaoHttp = 0;   // Variável de controle do botão virtual.
char request[1024];         // Buffer global para armazenar a última requisição HTTP recebida

// HTML de resposta que será enviado para o navegador
#define HTTP_RESPONSE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" \
"<!DOCTYPE html>" \
"<html lang=\"pt-br\">" \
"  <head>" \
"    <meta charset=\"UTF-8\">" \
"    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" \
"    <title>Botão e LED com HTTP</title>" \
"  </head>" \
"  <body>" \
"    <h1>Controle de LED via HTTP</h1>" \
"    <div class=\"button-container\">" \
"      <a class=\"button button-on\" href=\"/led/on\">Ligar LED</a>" \
"      <a class=\"button button-off\" href=\"/led/off\">Desligar LED</a>" \
"    </div>" \
"  </body>" \
"</html>"

// Função de callback para processar requisições HTTP
static err_t http_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err) {
  if (p == NULL) {
      // Cliente fechou a conexão
      tcp_close(tpcb);
      return ERR_OK;
  }

  // Copia a requisição recebida para o buffer global
  strncpy(request, (char *)p->payload, sizeof(request) - 1);
  request[sizeof(request) - 1] = '\0'; // Garante que a string será terminada corretamente

  // A página HTML (HTTP_RESPONSE) é enviada como resposta
  tcp_write(tpcb, HTTP_RESPONSE, strlen(HTTP_RESPONSE), TCP_WRITE_FLAG_COPY);

  // Libera o buffer recebido
  pbuf_free(p);

  return ERR_OK; // Retorna erro OK para indicar que a requisição foi processada com sucesso
}

// Callback de conexão: associa o http_callback à conexão
static err_t connection_callback(void *arg, struct tcp_pcb *newpcb, err_t err) {
  tcp_recv(newpcb, http_callback);  // Associa o callback HTTP
  return ERR_OK;
}

// Função de setup do servidor TCP
static void start_http_server(void) {
  struct tcp_pcb *pcb = tcp_new();
  if (!pcb) {
      printf("Erro ao criar PCB\n"); // PCB (Protocol Control Block) é uma estrutura de dados que contém informações sobre a conexão TCP, como o estado da conexão, os buffers de envio e recebimento, e as opções de controle.
      return;
  }

  // Liga o servidor na porta 80
  if (tcp_bind(pcb, IP_ADDR_ANY, 80) != ERR_OK) {
      printf("Erro ao ligar o servidor na porta 80\n");
      return;
  }

  pcb = tcp_listen(pcb);  // Coloca o PCB em modo de escuta
  tcp_accept(pcb, connection_callback);  // Associa o callback de conexão

  printf("Servidor HTTP rodando na porta 80...\n");
}

int main()
{
  stdio_init_all();

  printf("Iniciando servidor HTTP\n");

  // Inicializa o Wi-Fi e verifica se ocorreu algum erro
  if (cyw43_arch_init()) // Verifica se cyw43_arch_init() retorna 0, se não, significa que houve erro na inicialização do Wi-Fi.
  {
      printf("Erro ao inicializar o Wi-Fi\n");
      return 1;
  }

  // Habilita o modo estação (STA) para conectar a uma rede Wi-Fi 
  cyw43_arch_enable_sta_mode();
  printf("Conectando ao Wi-Fi...\n");

  // Tenta conectar ao Wi-Fi usando as credenciais definidas e um timeout de 10 segundos
  if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 10000)) {
    printf("Falha ao conectar ao Wi-Fi\n");
    return 1;
  }
  else
  {
    printf("Conectado ao Wi-Fi.\n");

    // Obtém o endereço IP atribuído à interface de rede
    uint8_t *ip_address = (uint8_t*)&(cyw43_state.netif[0].ip_addr.addr);
    printf("Endereço IP: %d.%d.%d.%d\n", ip_address[0], ip_address[1], ip_address[2], ip_address[3]);
  }

  printf("Wi-Fi conectado!\n"); // Confirma que a conexão foi bem-sucedida
  printf("Acesse o endereço IP\n");

  // Inicializa o servidor HTTP
  start_http_server();

  gpio_init(led); // Inicializa o pino do LED
  gpio_set_dir(led, GPIO_OUT); // Define o pino do LED como saída

  while (true)
  {
    cyw43_arch_poll();  // Necessário para manter o Wi-Fi ativo

    // Verifica se o cliente requisitou ligar ou desligar o LED
    if (strstr(request, "GET /led/on"))
    {
      estadoBotaoHttp = 1; // Define o estado do botão virtual como pressionado
    }
    else if (strstr(request, "GET /led/off"))
    {
      estadoBotaoHttp = 0; // Define o estado do botão virtual como não pressionado
    }

    // Atualiza o estado do LED com base na variável de controle
    if (estadoBotaoHttp == 1) // Se o botão virtual foi pressionado
    {
      gpio_put(led, 1); // Liga o LED
      printf("LED ligado\n");
    }
    else
    {
      gpio_put(led, 0); // Desliga o LED
    }
  }
}