--------------------------------HTTP-----------------------------
- HTTP (Hypertext Transfer Protocol) é um protocolo de comunicação utilizado para a transferência de dados na web. Ele é baseado em um modelo cliente-servidor, onde o cliente (geralmente um navegador) faz requisições a um servidor, que responde com os dados solicitados.

- O navegador faz um request(requisição/pedido) HTTP para o servidor, que pode incluir informações como o método (GET, POST, PUT, DELETE), o URL do recurso solicitado e cabeçalhos adicionais.
- O servidor processa a requisição e envia um response (resposta) HTTP de volta ao cliente, que pode incluir o status da requisição (200 OK, 404 Not Found, etc.) e os dados solicitados.

- No entanto, isso não acontece de forma direta, no caminho entre o cliente e o servidor, existem diversos intermediários, como roteadores, proxies, gateways e balanceadores de carga, que podem modificar ou inspecionar as requisições e respostas. Quem define o caminho que os dados vão percorrer e onde ele vai chegar é o protocolo IP (Internet Protocol).
- O IP é responsável por endereçar os pacotes de dados e garantir que eles cheguem ao destino correto. Ele funciona em conjunto com o HTTP, que é responsável por formatar e transferir os dados. Cada dispositivo conectado à internet possui um endereço IP único, que é utilizado para identificar e localizar o dispositivo na rede.
- O IP é um protocolo de camada de rede, enquanto o HTTP é um protocolo de camada de aplicação. Isso significa que o IP lida com a entrega dos pacotes de dados, enquanto o HTTP lida com a formatação e transferência dos dados em si.

- Contudo, não é porque o IP fez o dado chegar ao destino que ele vai ser entregue corretamente. Para isso, existem os protocolos de transporte, como o TCP (Transmission Control Protocol) e o UDP (User Datagram Protocol). O TCP é um protocolo orientado a conexão, que garante a entrega dos dados na ordem correta e sem erros. Caso falte algum pacote, o TCP reenvia. Já o UDP é um protocolo não orientado a conexão, que não garante a entrega dos dados e pode enviá-los em qualquer ordem.

- Digamos que uma informação está chegando ao servidor e há vários programas rodando nele, como ele sabe para qual programa enviar a informação? Para isso, existem as portas. Cada programa escuta em uma porta específica, e o servidor utiliza essa porta para direcionar os dados para o programa correto. As portas são numeradas de 0 a 65535, e as portas de 0 a 1023 são conhecidas como portas bem conhecidas (well-known ports), que são reservadas para serviços específicos, como HTTP (porta 80) e HTTPS (porta 443). Exemplos de programas que rodam na porta 80 e conhecem HTTP são: Apache, Nginx, IIS, Tomcat, Node, etc.

- O HTTP 1.1 é a versão mais recente do protocolo HTTP, que introduziu melhorias em relação às versões anteriores.

° Como funciona o request/pedido:
1 - Linha de pedido: O cliente envia uma linha de pedido, que inclui o método HTTP (GET, POST, PUT, DELETE), o URL do recurso solicitado e a versão do protocolo HTTP. Exemplo: GET /index.html HTTP/1.1
2 - Cabeçalhos gerais(iguais na requisição e na resposta): O cliente envia cabeçalhos que podem incluir date(data/momento em que a mensagem foi enviada), pragma(quem enviou a mensagem), cache-control(controle de cache), connection(conexão), trailer(trailer), transfer-encoding(codificação de transferência), upgrade(atualização), via(quem enviou a mensagem) e warning(aviso). Exemplo: Date: Wed, 21 Oct 2015 07:28:00 GMT
Cache-Control: no-cache (sem cache)
Connection: keep-alive (mantenha a conexão aberta)
3 - Cabeçalhos de requisição: O cliente pode enviar cabeçalhos adicionais específicos para a requisição, como informações de autenticação, cookies e outros dados relevantes. Podem incluir: Accept(preferênciacde tipo de arquivo), Accept-Charset(conjunto de caracteres aceitos), Accept-Encoding(codificação aceita), Accept-Language(língua aceita), Authorization(autorização), from(de quem é o pedido), referer(de onde veio o pedido), user-agent(quem fez o pedido), proxy-authorization(autorização do proxy), if-modified-since(se o recurso foi modificado desde a data especificada), if-match(se o recurso corredsponde ao valor especificado), expect(o que o cliente espera do servidor), host (host do servidor - é um parâmetro obrigatório), etc.
Exemplo: Accept-Language: pt-BR
Host: www.exemplo.com
User-Agent: Mozilla
4 - Cabeçalhos de entidade: É o que você entregq de conteúdo. O cliente pode enviar cabeçalhos adicionais específicos para o corpo da mensagem, como o tipo de conteúdo e o tamanho do corpo. Exemplo: Content-Type: application/json
5 - Entidade/recurso: O cliente pode enviar um corpo de mensagem, que inclui dados adicionais, como informações de formulário ou arquivos. Isso é comum em métodos como POST e PUT.

° Como funciona o response/resposta:
1 - Linha de status: O servidor envia uma linha de status, que inclui a versão do protocolo HTTP, o código de status (200 - OK, 404 - Not Found, etc.) e uma descrição do status. Exemplo: HTTP/1.1 200 OK
2 - Cabeçalhos gerais: Os mesmos do request
3 - Cabeçalhos de resposta: O servidor pode enviar cabeçalhos adicionais específicos para a resposta, como informações sobre o servidor, cookies e outros dados relevantes. Podem incluir: Location (localização do recurso), retry-after(tente novamente depois), server(servidor), set-cookie(cookie), vary(variação), www-authenticate(autenticação), etc. Exemplo: Server: Apache/2.4.1 (Unix) OpenSSL/1.0.1e-fips mod_bwlimited/1.4
4 - Cabeçalhos de entidade: Os mesmos do request
5 - Entidade/recurso: O servidor pode enviar um corpo de mensagem, que inclui os dados solicitados pelo cliente, como uma página da web, uma imagem ou um arquivo. Isso é comum em métodos como GET e POST. Exemplo: {"name": "Iza", "age": 19}

° Métodos HTTP: 
- GET: O método GET é utilizado para solicitar um recurso do servidor. Ele é o método mais comum e é utilizado para recuperar dados, como páginas da web, imagens, arquivos, dados de uma API. O GET não deve ser utilizado para enviar dados sensíveis, pois os dados são enviados na URL e podem ser visualizados por terceiros.
- POST: O método POST é utilizado para enviar dados ao servidor. Ele é comumente utilizado para enviar informações de formulários, como nome, e-mail e senha. Os dados são enviados no corpo da mensagem e não são visíveis na URL. O POST é mais seguro que o GET para enviar dados sensíveis, mas ainda assim não é recomendado para enviar informações confidenciais, como senhas ou números de cartão de crédito.
- PUT: O método PUT é utilizado para atualizar um recurso existente no servidor. Ele é semelhante ao POST, mas é utilizado para substituir um recurso existente em vez de criar um novo. O PUT é comumente utilizado em APIs RESTful para atualizar dados.
- DELETE: O método DELETE é utilizado para excluir um recurso do servidor. Ele é comumente utilizado em APIs RESTful para excluir dados.
- PATCH: O método PATCH é utilizado para aplicar alterações parciais a um recurso existente no servidor. Ele é semelhante ao PUT, mas é utilizado para atualizar apenas uma parte do recurso em vez de substituí-lo completamente. O PATCH é comumente utilizado em APIs RESTful para atualizar dados.
- OPTIONS: O método OPTIONS é utilizado para solicitar informações sobre os métodos HTTP suportados pelo servidor para um recurso específico. Ele é comumente utilizado em APIs RESTful para verificar quais métodos estão disponíveis para um recurso.
- HEAD: O método HEAD é utilizado para solicitar apenas os cabeçalhos de um recurso, sem o corpo da mensagem. Ele é comumente utilizado para verificar se um recurso existe ou para obter informações sobre o recurso, como o tamanho e a data de modificação.
- TRACE: O método TRACE é utilizado para solicitar uma cópia da requisição enviada pelo cliente, para fins de depuração. Ou seja, ele retorna para você exatamente as informações que chegaram ao servidor quando você fez o pedido, mostrando se a mensagem chegou exatamente como você enviou. Ele é raramente utilizado e pode ser desativado em servidores por motivos de segurança.
- CONNECT: O método CONNECT é utilizado para estabelecer um túnel de comunicação com o servidor, geralmente para conexões HTTPS. Ele é comumente utilizado em proxies e firewalls para permitir a comunicação segura entre o cliente e o servidor.

----------------Exemplo de aplicação HTTP em JavaScript--------------------

const http = require('http'); // Importa o módulo http do Node.js

const srv = http.createServer((req, res) => { // Cria um servidor HTTP para lidar com requisições e respostas
    console.log("Método :" + req.method); // Exibe o método requisição no console
    console.log("Headers :" + req.headers); // Exibe os cabeçalhos da requisição no console
    console.log("Versão do http :" + req.httpVersion); // Exibe a versão do HTTP da requisição no console

    res.end("Ola, mundo!"); // Envia a resposta "Olá, mundo!" e encerra a conexão
});

srv.listen(3001, () => { // Inicia o servidor na porta 3001
    console.log("Servidor rodando na porta 3001"); // Exibe uma mensagem no console indicando que o servidor está rodando
}); 

//OBS: Eu testei em um arquivo .js e funcionou. No terminal eu escrevi: node NomeDoArquivo.js e depois no navegador eu escrevi: http://localhost:3001/ 

Também é possível mandar um HTML como resposta, assim:

const http = require('http');

const srv = http.createServer((req, res) => {
  console.log("Método: " + req.method);
  console.log("Headers: " + JSON.stringify(req.headers));
  console.log("Versão do http: " + req.httpVersion);

  res.writeHead(200, {
    'Content-Type': 'text/html'
  });

  res.write(`<!DOCTYPE html>
  <html lang="pt-br">
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>HTML e HTTP</title>
  </head>
  <body>
    <h1 style="color: blue">Olá, mundo!</h1>
    <p>Essa é uma página HTML gerada pelo Node.js</p>
  </body>
  </html>`);

  res.end();
});

srv.listen(3001, () => {
  console.log("Servidor rodando na porta 3001");
});