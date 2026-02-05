#include <iostream>
#include "Ponto.h"
#include <memory>

/*
╔═══════════════════════════════════════════════════════════════════════════════════════╗
║                    EXPLICAÇÃO COMPLETA SOBRE SMART POINTERS                            ║
╚═══════════════════════════════════════════════════════════════════════════════════════╝

█ O QUE SÃO SMART POINTERS?

Smart pointers são "envelopes inteligentes" que gerem automaticamente a memória dinâmica.
Ao contrário dos ponteiros tradicionais (raw pointers), libertam a memória automaticamente
quando já não são necessários, evitando memory leaks e tornando o código mais seguro.

┌─────────────────────────────────────────────────────────────────────────────────────┐
│ PROBLEMA COM PONTEIROS TRADICIONAIS (RAW POINTERS):                                 │
├─────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                      │
│   Ponto* p = new Ponto(10, 20);  // Aloca memória na heap                          │
│   // ... usar p ...                                                                 │
│   delete p;  // TENS que te lembrar de libertar!                                    │
│                                                                                      │
│   PROBLEMAS:                                                                         │
│   ❌ Esqueceres o delete → Memory Leak (memória perdida para sempre)                │
│   ❌ Fazer delete duas vezes → Crash do programa                                    │
│   ❌ Usar o ponteiro depois do delete → Comportamento indefinido (Seg Fault)        │
│                                                                                      │
└─────────────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────────────┐
│ SOLUÇÃO: SMART POINTERS                                                             │
├─────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                      │
│   std::unique_ptr<Ponto> p = std::make_unique<Ponto>(10, 20);                      │
│   // ... usar p ...                                                                 │
│   // Não é preciso delete! A memória é libertada automaticamente!                   │
│                                                                                      │
│   VANTAGENS:                                                                         │
│   ✅ Libertam memória automaticamente quando já não são precisos                    │
│   ✅ Não há memory leaks                                                            │
│   ✅ Código mais seguro e fácil de manter                                           │
│   ✅ Seguem o princípio RAII (Resource Acquisition Is Initialization)               │
│                                                                                      │
└─────────────────────────────────────────────────────────────────────────────────────┘


█ OS 3 TIPOS DE SMART POINTERS


╔═══════════════════════════════════════════════════════════════════════════════════╗
║  1. std::unique_ptr - O DONO EXCLUSIVO 👑                                          ║
╚═══════════════════════════════════════════════════════════════════════════════════╝

   std::unique_ptr<Ponto> spu = std::make_unique<Ponto>(10, 20);

   CARACTERÍSTICAS:
   • Há UM SÓ dono do objeto
   • Quando o unique_ptr morre (sai do scope), o objeto também é destruído
   • NÃO pode ser copiado (seria ter 2 donos, o que viola a regra!)
   • Pode ser MOVIDO com std::move() (transfere a propriedade)
   • É o mais eficiente (zero overhead)

   ANALOGIA: 
   É como uma chave de casa única. Só existe UMA chave, e quem tem a chave é o dono.
   Se quiseres dar a chave a outra pessoa, tens que a entregar (move), e deixas de ter.

   QUANDO USAR:
   • Quando tens um objeto que pertence EXCLUSIVAMENTE a um sítio
   • Quando não precisas de partilhar o objeto com mais ninguém
   • Quando queres garantir que só há UM dono

   EXEMPLO PRÁTICO:
   • Um ficheiro aberto (só um gestor deve controlar o ficheiro)
   • Um recurso de sistema (socket, handle, etc.)


╔═══════════════════════════════════════════════════════════════════════════════════╗
║  2. std::shared_ptr - DONOS PARTILHADOS 👥                                         ║
╚═══════════════════════════════════════════════════════════════════════════════════╝

   std::shared_ptr<Ponto> sps1 = std::make_shared<Ponto>(30, 40);
   std::shared_ptr<Ponto> sps2 = sps1;  // PARTILHAM o mesmo objeto!

   CARACTERÍSTICAS:
   • Pode haver VÁRIOS donos do mesmo objeto
   • Usa um CONTADOR DE REFERÊNCIAS (quantos shared_ptr apontam para o objeto)
   • O objeto só é destruído quando o ÚLTIMO shared_ptr morre (contador = 0)
   • Pode ser copiado livremente
   • Ligeiramente menos eficiente que unique_ptr (overhead do contador)

   CONTADOR DE REFERÊNCIAS:
   • Cada vez que copias um shared_ptr, o contador aumenta (+1)
   • Cada vez que um shared_ptr morre, o contador diminui (-1)
   • Quando o contador chega a 0, o objeto é destruído automaticamente

   ANALOGIA:
   É como uma casa partilhada por vários amigos. Cada um tem uma chave.
   A casa só é vendida/destruída quando o ÚLTIMO amigo sair (devolver a chave).

   QUANDO USAR:
   • Quando o objeto precisa de ser partilhado por vários "donos"
   • Quando não sabes à partida quem será o último a usar o objeto
   • Quando vários sistemas precisam de aceder ao mesmo objeto simultaneamente

   EXEMPLO PRÁTICO:
   • Cache partilhada por vários threads
   • Recursos partilhados (ex: configurações globais)
   • Grafos onde vários nós apontam para o mesmo objeto


╔═══════════════════════════════════════════════════════════════════════════════════╗
║  3. std::weak_ptr - O OBSERVADOR 👀                                                ║
╚═══════════════════════════════════════════════════════════════════════════════════╝

   std::weak_ptr<Ponto> spw;
   {
       auto sps = std::make_shared<Ponto>(50, 60);
       spw = sps;  // weak_ptr "observa" mas NÃO é dono
   } // sps morre, objeto é destruído
   
   // spw ainda existe, mas o objeto já não!
   if (spw.expired()) {
       cout << "Objeto já não existe!\n";
   }

   CARACTERÍSTICAS:
   • NÃO é dono do objeto (não controla a sua existência)
   • Permite "espiar" um objeto controlado por shared_ptr
   • NÃO incrementa o contador de referências
   • NÃO impede que o objeto seja destruído
   • Consegue VERIFICAR se o objeto ainda existe (.expired())
   • Precisa ser "promovido" a shared_ptr para usar o objeto (.lock())

   FUNÇÕES IMPORTANTES:
   • expired() → Retorna true se o objeto já não existe
   • lock()    → Retorna um shared_ptr temporário (ou nullptr se já não existe)

   ANALOGIA:
   É como estar numa lista de espera para um evento. Podes ver se há vagas disponíveis,
   mas não controlas se o evento é cancelado. Se for cancelado, ficas sem nada.

   QUANDO USAR:
   • Quando queres observar um objeto sem controlar a sua existência
   • Para quebrar ciclos de referências circulares com shared_ptr
   • Em sistemas de cache onde queres verificar se o objeto ainda existe
   • Para implementar padrões Observer

   EXEMPLO PRÁTICO:
   • Sistema de notificações (observadores que podem deixar de existir)
   • Cache que verifica se o objeto ainda está válido
   • Relações entre objetos onde não queres dependências circulares


█ QUANDO USAR CADA TIPO - RESUMO

┌──────────────────┬────────────────────────────────────────────────────────────────┐
│ TIPO             │ QUANDO USAR                                                    │
├──────────────────┼────────────────────────────────────────────────────────────────┤
│ unique_ptr       │ • Propriedade exclusiva (1 dono)                              │
│                  │ • Não precisas de partilhar                                    │
│                  │ • Melhor performance                                           │
├──────────────────┼────────────────────────────────────────────────────────────────┤
│ shared_ptr       │ • Propriedade partilhada (vários donos)                       │
│                  │ • Não sabes quem será o último a usar                          │
│                  │ • Precisas de partilhar entre vários sistemas                  │
├──────────────────┼────────────────────────────────────────────────────────────────┤
│ weak_ptr         │ • Observar sem controlar                                       │
│                  │ • Quebrar ciclos de referências                                │
│                  │ • Verificar se objeto ainda existe                             │
└──────────────────┴────────────────────────────────────────────────────────────────┘


█ SINTAXE IMPORTANTE

CRIAR SMART POINTERS:
   std::unique_ptr<Ponto> u = std::make_unique<Ponto>(1, 2);     // C++14+
   std::shared_ptr<Ponto> s = std::make_shared<Ponto>(3, 4);     // C++11+
   std::weak_ptr<Ponto> w = s;  // weak_ptr só pode ser criado a partir de shared_ptr

ACEDER AO OBJETO:
   u->mostra();      // Acede a funções/membros (igual a ponteiro raw)
   (*u).mostra();    // Alternativa (desreferencia primeiro)

COPIAR/ATRIBUIR:
   auto u2 = std::move(u);  // unique_ptr: TEM que usar std::move (transfere propriedade)
   auto s2 = s;              // shared_ptr: Cópia normal (ambos são donos)
   auto w2 = w;              // weak_ptr: Cópia normal (ambos observam)

WEAK_PTR - VERIFICAR E USAR:
   if (w.expired()) {                           // Verifica se o objeto ainda existe
       cout << "Objeto foi destruído!\n";
   }
   
   if (auto sp = w.lock()) {                    // Tenta promover a shared_ptr
       sp->mostra();                             // Se conseguiu, usa o objeto
   } else {
       cout << "Objeto já não existe!\n";
   }


█ CICLO DE VIDA E CONTADOR DE REFERÊNCIAS

EXEMPLO COM shared_ptr:

   1. std::shared_ptr<Ponto> s1 = std::make_shared<Ponto>(1, 1);
      → Objeto criado | Contador = 1 | Dono: s1

   2. std::shared_ptr<Ponto> s2 = s1;
      → Contador = 2 | Donos: s1, s2

   3. std::weak_ptr<Ponto> w = s1;
      → Contador = 2 (weak_ptr NÃO incrementa!) | Observador: w

   4. s1 morre (sai do scope)
      → Contador = 1 | Dono: s2

   5. s2 morre (sai do scope)
      → Contador = 0 | OBJETO DESTRUÍDO AUTOMATICAMENTE!

   6. w ainda existe, mas w.expired() = true (objeto foi destruído)


█ VANTAGENS DOS SMART POINTERS

✅ GESTÃO AUTOMÁTICA DE MEMÓRIA
   • Não precisas de delete manual
   • Evita memory leaks

✅ EXCEPTION SAFETY
   • Se uma exceção for lançada, a memória é libertada automaticamente
   • Com ponteiros raw, podias perder a referência e ter memory leak

✅ SEGURANÇA
   • Evita dangling pointers (ponteiros para memória inválida)
   • Evita double delete (destruir o mesmo objeto duas vezes)

✅ INTENÇÃO CLARA
   • unique_ptr → "Este objeto é MEU"
   • shared_ptr → "Este objeto é NOSSO"
   • weak_ptr → "Estou só a OBSERVAR"


█ NOTA IMPORTANTE: RAII (Resource Acquisition Is Initialization)

Smart pointers seguem o princípio RAII:
• O recurso (memória) é adquirido no construtor
• O recurso é libertado no destrutor
• Quando o smart pointer sai do scope, o destrutor é chamado automaticamente
• Isto garante que a memória é SEMPRE libertada, mesmo em caso de exceções!

╔═══════════════════════════════════════════════════════════════════════════════════╗
║                    FIM DA EXPLICAÇÃO TEÓRICA                                       ║
║                    AGORA VAMOS VER O CÓDIGO NA PRÁTICA!                            ║
╚═══════════════════════════════════════════════════════════════════════════════════╝
*/


int main() {
    
    /*
    ═════════════════════════════════════════════════════════════════════════════
                                ZONA INICIAL
    ═════════════════════════════════════════════════════════════════════════════
    
    Aqui declaramos um weak_ptr FORA de todos os blocos.
    Este ponteiro vai "sobreviver" aos blocos B1, B2 e B3.
    */
    
    std::weak_ptr<Ponto> spw;
    // spw foi criado mas ainda NÃO aponta para nada (está vazio)
    // É um OBSERVADOR que mais tarde vai "espiar" um objeto criado noutro sítio
    
    std::cout << "Inicio Bloco 1" << std::endl;
    
    
    /*
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                           BLOCO B1 - unique_ptr                            ║
    ╚═══════════════════════════════════════════════════════════════════════════╝
    
    OBJETIVO: Criar um objeto Ponto que NÃO pode ser partilhado
    SOLUÇÃO: Usar std::unique_ptr (dono exclusivo)
    */
    {
        // ═══ PASSO 1: Criar o unique_ptr ═══
        
        std::unique_ptr<Ponto> spu = std::make_unique<Ponto>(1, 1);
        
        /* EXPLICAÇÃO DETALHADA:
         * 
         * std::unique_ptr<Ponto> spu
         *   │         │       │   └─→ Nome da variável
         *   │         │       └─────→ Tipo do objeto apontado (Ponto)
         *   │         └─────────────→ Template do smart pointer
         *   └───────────────────────→ Namespace std (Standard Library)
         * 
         * std::make_unique<Ponto>(1, 1)
         *   │       │         │   └─→ Argumentos para o construtor de Ponto
         *   │       │         └─────→ Tipo a criar
         *   │       └───────────────→ Função que cria o objeto E o unique_ptr
         *   └───────────────────────→ Forma moderna e segura de criar (C++14+)
         * 
         * ALTERNATIVA (não recomendada):
         * std::unique_ptr<Ponto> spu(new Ponto(1, 1));
         * 
         * Por que usar make_unique?
         * ✅ Mais seguro (exception-safe)
         * ✅ Mais eficiente
         * ✅ Menos código
         * ✅ Estilo moderno de C++
         */
        
        // 📢 MENSAGEM NA CONSOLA: "CONSTR. Ponto com 1,1"
        // O construtor de Ponto foi chamado e imprimiu esta mensagem
        
        
        // ═══ PASSO 2: Aceder ao objeto ═══
        
        spu->mostra();
        
        /* EXPLICAÇÃO:
         * 
         * spu->mostra() é equivalente a (*spu).mostra()
         * O operador -> permite aceder aos membros do objeto apontado
         * 
         * NOTA: Não precisas de verificar se spu é nullptr porque
         * make_unique garante que o objeto foi criado com sucesso
         * (ou lança uma exceção std::bad_alloc se não houver memória)
         */
        
        // 📢 MENSAGEM NA CONSOLA: "Ponto com 1,1"
        
        
        // ═══ PASSO 3: Fim do bloco - Destruição automática ═══
        
        std::cout << "Fim do Bloco B1 (spu vai ser destruido)" << std::endl;
        
        /* O QUE VAI ACONTECER QUANDO O BLOCO ACABAR:
         * 
         * 1. O bloco } é encontrado
         * 2. Todas as variáveis locais (neste caso, spu) vão ser destruídas
         * 3. O destrutor de unique_ptr é chamado automaticamente
         * 4. unique_ptr chama o destrutor do objeto Ponto
         * 5. A memória é libertada automaticamente
         * 
         * ESTE É O "MAGIA" DOS SMART POINTERS!
         * Não precisas de fazer delete spu ou delete do Ponto!
         * Tudo é gerido automaticamente!
         */
        
    } // ← Aqui o spu morre e leva o Ponto(1,1) com ele!
    
    // 📢 MENSAGEM NA CONSOLA: "DESTR. Ponto com 1,1"
    // O destrutor de Ponto foi chamado automaticamente!
    
    
    /*
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                      BLOCO B2 - shared_ptr e weak_ptr                      ║
    ╚═══════════════════════════════════════════════════════════════════════════╝
    
    OBJETIVO: 
    • Criar um objeto Ponto que PODE ser partilhado
    • Ter vários "donos" do mesmo objeto
    • Ter um observador (weak_ptr) que não controla a existência do objeto
    */
    {
        std::cout << "\nInicio do Bloco B2" << std::endl;
        
        // ═══ PASSO 1: Criar o primeiro shared_ptr (sps1) ═══
        
        std::shared_ptr<Ponto> sps1 = std::make_shared<Ponto>(2, 2);
        
        /* EXPLICAÇÃO DETALHADA:
         * 
         * std::shared_ptr<Ponto> sps1
         *   └─→ Cria um shared_ptr que pode ser partilhado com outros
         * 
         * std::make_shared<Ponto>(2, 2)
         *   └─→ Cria um Ponto(2,2) na heap com contador de referências
         * 
         * ESTADO ATUAL:
         * ┌─────────────────────────────────────────┐
         * │  Ponto(2,2)                             │
         * │  Contador de referências: 1             │
         * │  ↑                                      │
         * │  └── sps1 (dono)                        │
         * └─────────────────────────────────────────┘
         */
        
        // 📢 MENSAGEM: "CONSTR. Ponto com 2,2"
        
        sps1->mostra();
        // 📢 MENSAGEM: "Ponto com 2,2"
        
        
        // ═══ PASSO 2: Atribuir ao weak_ptr (spw) ═══
        
        spw = sps1;
        
        /* EXPLICAÇÃO DETALHADA:
         * 
         * O weak_ptr (spw) passa a "observar" o mesmo objeto que sps1
         * 
         * IMPORTANTE: O contador de referências NÃO aumenta!
         * O weak_ptr não é "dono", apenas observa!
         * 
         * ESTADO ATUAL:
         * ┌─────────────────────────────────────────┐
         * │  Ponto(2,2)                             │
         * │  Contador de referências: 1             │ ← NÃO mudou!
         * │  ↑        ↑                             │
         * │  │        └── spw (observador) 👀       │
         * │  └── sps1 (dono) 👑                     │
         * └─────────────────────────────────────────┘
         * 
         * Por que usar weak_ptr?
         * • Queremos que o spw sobreviva ao bloco B2
         * • Mas não queremos que spw impeça a destruição do Ponto
         * • Se usássemos shared_ptr, o objeto nunca seria destruído no fim do B2!
         */
        
        
        // ═══ PASSO 3: Criar um segundo shared_ptr (sps2) ═══
        
        std::shared_ptr<Ponto> sps2 = sps1;
        
        /* EXPLICAÇÃO DETALHADA:
         * 
         * Esta linha COPIA o shared_ptr sps1 para sps2
         * Ambos apontam para o MESMO objeto Ponto(2,2)
         * 
         * NOTA: Isto é uma CONSTRUÇÃO POR CÓPIA (não uma atribuição)
         * porque sps2 ainda não existia e está a ser criado agora
         * 
         * ESTADO ATUAL:
         * ┌─────────────────────────────────────────┐
         * │  Ponto(2,2)                             │
         * │  Contador de referências: 2             │ ← Aumentou!
         * │  ↑        ↑        ↑                    │
         * │  │        │        └── spw (observador) │
         * │  │        └── sps2 (dono) 👑            │
         * │  └── sps1 (dono) 👑                     │
         * └─────────────────────────────────────────┘
         * 
         * O objeto tem agora 2 donos: sps1 e sps2
         * Só será destruído quando AMBOS morrerem!
         */
        
        sps2->mostra();
        // 📢 MENSAGEM: "Ponto com 2,2"
        
        
        // ═══ PASSO 4: Usar o weak_ptr (spw) ═══
        
        std::cout << "\nTentando aceder ao Ponto atraves do weak_ptr (spw):" << std::endl;
        
        if (std::shared_ptr<Ponto> sp = spw.lock()) {
            
            /* EXPLICAÇÃO DETALHADA DE spw.lock():
             * 
             * lock() tenta "promover" o weak_ptr a um shared_ptr temporário
             * 
             * FUNCIONAMENTO:
             * 1. Verifica se o objeto ainda existe
             * 2. Se SIM: cria um shared_ptr temporário (sp) e retorna-o
             * 3. Se NÃO: retorna um shared_ptr vazio (nullptr)
             * 
             * NESTE MOMENTO:
             * • O objeto ainda existe (sps1 e sps2 ainda estão vivos)
             * • lock() consegue criar o shared_ptr temporário
             * • O contador AUMENTA temporariamente para 3
             * 
             * ESTADO ATUAL (dentro do if):
             * ┌─────────────────────────────────────────┐
             * │  Ponto(2,2)                             │
             * │  Contador de referências: 3             │ ← Temporariamente!
             * │  ↑        ↑        ↑        ↑           │
             * │  │        │        │        └── spw     │
             * │  │        │        └── sp (temporário)  │
             * │  │        └── sps2                      │
             * │  └── sps1                               │
             * └─────────────────────────────────────────┘
             */
            
            std::cout << "Objeto existe! Vou mostrar:" << std::endl;
            sp->mostra();
            // 📢 MENSAGEM: "Ponto com 2,2"
            
            /* Quando o bloco if acaba:
             * • sp morre (é uma variável local do if)
             * • Contador volta a 2
             */
            
        } else {
            // Este else NÃO vai ser executado porque o objeto ainda existe!
            std::cout << "Objeto ja nao existe" << std::endl;
        }
        
        std::cout << "\nFim do Bloco B2 (sps1 e sps2 vao ser destruidos)" << std::endl;
        
        /* O QUE VAI ACONTECER QUANDO O BLOCO B2 ACABAR:
         * 
         * 1. sps1 morre → Contador diminui para 1
         * 2. sps2 morre → Contador diminui para 0
         * 3. CONTADOR = 0! → O objeto Ponto(2,2) é DESTRUÍDO!
         * 4. spw continua vivo (está fora do bloco)
         * 5. spw agora aponta para "nada" (o objeto foi destruído)
         * 6. spw.expired() vai retornar true
         * 
         * ESTADO APÓS O BLOCO:
         * ┌─────────────────────────────────────────┐
         * │  spw (observador)                       │
         * │  ↓                                      │
         * │  X (objeto foi destruído)               │
         * └─────────────────────────────────────────┘
         */
        
    } // ← Aqui sps1 e sps2 morrem, e o Ponto(2,2) é destruído!
    
    // 📢 MENSAGEM: "DESTR. Ponto com 2,2"
    
    
    /*
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                     BLOCO B3 - Verificação com weak_ptr                    ║
    ╚═══════════════════════════════════════════════════════════════════════════╝
    
    OBJETIVO: Tentar aceder ao objeto através do weak_ptr (spw)
    RESULTADO ESPERADO: O objeto já não existe!
    */
    {
        std::cout << "\nInicio do Bloco B3" << std::endl;
        std::cout << "Tentando aceder ao Ponto atraves do weak_ptr (spw):" << std::endl;
        
        // ═══ Tentar usar o weak_ptr ═══
        
        if (std::shared_ptr<Ponto> sp = spw.lock()) {
            
            /* ESTE BLOCO NÃO VAI SER EXECUTADO!
             * 
             * Por quê?
             * • O objeto Ponto(2,2) foi destruído no fim do bloco B2
             * • spw.lock() verifica se o objeto ainda existe
             * • Como NÃO existe, lock() retorna um shared_ptr vazio (nullptr)
             * • O if falha e entra no else
             */
            
            sp->mostra();
            
        } else {
            
            /* ESTE BLOCO VAI SER EXECUTADO!
             * 
             * EXPLICAÇÃO:
             * • O objeto foi destruído no fim do bloco B2
             * • spw ainda existe (foi declarado fora dos blocos)
             * • Mas spw agora aponta para "nada" (o objeto já não existe)
             * • lock() falhou e devolveu nullptr
             * 
             * ISTO DEMONSTRA A UTILIDADE DO weak_ptr:
             * ✅ Conseguimos verificar se o objeto ainda existe
             * ✅ Não causamos Segmentation Fault ao tentar aceder a memória inválida
             * ✅ Podemos tratar o caso de o objeto ter sido destruído
             * 
             * SE USÁSSEMOS UM PONTEIRO RAW:
             * Ponto* p = ...; // no B2
             * p->mostra();    // no B3 → CRASH! (Segmentation Fault)
             * 
             * O ponteiro raw não sabe que o objeto foi destruído!
             */
            
            std::cout << "Objeto ja nao existe" << std::endl;
            // 📢 MENSAGEM: "Objeto ja nao existe"
        }
        
        // ═══ Verificação alternativa com expired() ═══
        
        std::cout << "\nVerificacao alternativa com expired():" << std::endl;
        
        if (spw.expired()) {
            std::cout << "spw.expired() = true → O objeto foi destruido!" << std::endl;
        } else {
            std::cout << "spw.expired() = false → O objeto ainda existe!" << std::endl;
        }
        
        /* EXPLICAÇÃO DE expired():
         * 
         * expired() retorna:
         * • true se o objeto foi destruído (contador de shared_ptr = 0)
         * • false se o objeto ainda existe
         * 
         * É uma forma rápida de verificar sem precisar de lock()
         * 
         * NOTA: Se usares lock(), não precisas de expired()
         * porque lock() já faz essa verificação internamente
         */
        
    } // Fim do bloco B3
    
    
    /*
    ═════════════════════════════════════════════════════════════════════════════
                            RESUMO DO QUE ACONTECEU
    ═════════════════════════════════════════════════════════════════════════════
    
    BLOCO B1 (unique_ptr):
    • ✅ Criámos um Ponto(1,1) com unique_ptr
    • ✅ unique_ptr é o dono exclusivo
    • ✅ No fim do bloco, o objeto foi destruído automaticamente
    
    BLOCO B2 (shared_ptr + weak_ptr):
    • ✅ Criámos um Ponto(2,2) com shared_ptr (sps1)
    • ✅ Partilhámos o objeto com outro shared_ptr (sps2)
    • ✅ Criámos um observador (spw) que não controla o objeto
    • ✅ Dentro do bloco, conseguimos aceder ao objeto via spw.lock()
    • ✅ No fim do bloco, o objeto foi destruído (contador = 0)
    
    BLOCO B3 (weak_ptr após destruição):
    • ✅ Tentámos aceder ao objeto via spw.lock()
    • ✅ lock() falhou porque o objeto já não existe
    • ✅ Evitámos um crash (Segmentation Fault)
    • ✅ Tratámos o caso de o objeto não existir
    
    
    ═════════════════════════════════════════════════════════════════════════════
                            MENSAGENS NA CONSOLA
    ═════════════════════════════════════════════════════════════════════════════
    
    Inicio Bloco 1
    CONSTR. Ponto com 1,1                    ← B1: Construção
    Ponto com 1,1                            ← B1: mostra()
    Fim do Bloco B1 (spu vai ser destruido)
    DESTR. Ponto com 1,1                     ← B1: Destruição automática
    
    Inicio do Bloco B2
    CONSTR. Ponto com 2,2                    ← B2: Construção
    Ponto com 2,2                            ← B2: sps1->mostra()
    Ponto com 2,2                            ← B2: sps2->mostra()
    
    Tentando aceder ao Ponto atraves do weak_ptr (spw):
    Objeto existe! Vou mostrar:
    Ponto com 2,2                            ← B2: sp->mostra() (lock funcionou)
    
    Fim do Bloco B2 (sps1 e sps2 vao ser destruidos)
    DESTR. Ponto com 2,2                     ← B2: Destruição automática
    
    Inicio do Bloco B3
    Tentando aceder ao Ponto atraves do weak_ptr (spw):
    Objeto ja nao existe                     ← B3: lock() falhou
    
    Verificacao alternativa com expired():
    spw.expired() = true → O objeto foi destruido!
    
    ═════════════════════════════════════════════════════════════════════════════
    */
    
    std::cout << "\nFim do programa!" << std::endl;
    return 0;
}

/*
╔═══════════════════════════════════════════════════════════════════════════════════╗
║                         CONCEITOS-CHAVE PARA RECORDAR                              ║
╚═══════════════════════════════════════════════════════════════════════════════════╝

1. UNIQUE_PTR:
   • Propriedade exclusiva (1 dono)
   • Não pode ser copiado
   • Pode ser movido com std::move()
   • Destruição automática quando sai do scope

2. SHARED_PTR:
   • Propriedade partilhada (vários donos)
   • Usa contador de referências
   • Destruição quando o último shared_ptr morre (contador = 0)
   • Pode ser copiado livremente

3. WEAK_PTR:
   • Não é dono (apenas observa)
   • Não incrementa o contador de referências
   • Permite verificar se o objeto ainda existe
   • Precisa de lock() para aceder ao objeto

4. QUANDO USAR CADA UM:
   • unique_ptr → Quando não precisas de partilhar (caso mais comum)
   • shared_ptr → Quando vários "donos" precisam do objeto
   • weak_ptr → Quando queres observar sem controlar

5. VANTAGENS DOS SMART POINTERS:
   ✅ Gestão automática de memória
   ✅ Sem memory leaks
   ✅ Exception-safe
   ✅ Evita dangling pointers
   ✅ Código mais seguro e limpo
*/
