## Page 1

&lt;img&gt;ISEC Engenharia logo&lt;/img&gt;

Instituto Superior de Engenharia de Coimbra
Departamento de Engenharia Informática e de Sistemas
Engenharia Informática

---

# Programação Orientada a Objetos 2025/2026

## Exercícios

**Ficha Nº 8** | Smart Pointers

### 1. Ponto dinâmico com smart pointers

Considere a classe Ponto cujo código é dado em seguida. Copie o código para o seu projeto e, salvo indicações em contrário, não pode mudar o código. Neste exercício **não pode** usar ponteiros *raw*.

**Ponto.h**
```c++
// includes e outras declarações omitidos
class Ponto {
public:
    Ponto(int cx, int cy);
    ~Ponto();
    void mostra() const;
private:
    int x, y;
};
```

**Ponto.cpp**
```c++
// includes e outras declarações omitidos
Ponto::Ponto(int cx, int cy) : x(cx), y(cy) { cout << "CONSTR. "; mostra(); }
Ponto::~Ponto() { cout << "DESTR. "; mostra(); }
void Ponto::mostra() const { cout << "Ponto com " << x << "," << y << "\n"; }
```

a) Escreva uma função *main* organizada em três blocos de código (blocos de instruções delimitadas por `{ }`). No enunciado, os blocos serão referidos por B1, B2 e B3. As perguntas desta alínea estão a seguir ao exemplo da função *main* pretendida.

Exemplo de função *main* pretendida
```c++
main() {
    // zona inicial
    {
        // bloco B1
    }
    {
        // bloco B2
    }
    {
        // bloco B3
    }
}
```

ISEC/DEIS – Engenharia Informática
Programação Orientada a Objetos - 25/26
&lt;page_number&gt;1 / 6&lt;/page_number&gt;

---


## Page 2

Questões desta alínea:

*   No bloco B1 crie um objeto Ponto dinâmico de forma que **não possa** ser partilhado. Aceda-lhe através de um ponteiro chamado `spu` de tipo adequado para demonstrar que o objeto Ponto existe. Explique as mensagens que aparecem.
*   Na zona inicial da função `main`, crie um ponteiro chamado `spw` para Ponto que permita partilhar, mas não controlar um objeto de tipo Ponto. No bloco B2 crie um objeto Ponto dinâmico partilhável. Aceda-lhe através de um ponteiro chamado `sps1` de tipo adequado para demonstrar que o objeto Ponto existe. Partilhe esse objeto Ponto com o ponteiro `spw` que criou na zona inicial. Aceda ao objeto Ponto através desse ponteiro `spw`. Partilhe o objeto com um segundo ponteiro chamado `sps2` que permita partilha (e controlar) esse objeto Ponto. O único ponteiro que existe fora dos blocos B1, B2, e B3 é o ponteiro `spw`.
*   Na zona B3 aceda ou tente aceder ao objeto Ponto, criado na zona B2, através do ponteiro `spw`. Verifica se o objeto existe antes de lhe aceder e explique o que aconteceu.

b) Escreva uma nova versão da função `main` sem qualquer bloco/zona. Experimente criar uma matriz de 10 objetos com cada um dos 3 tipos de ponteiro `smart`: não partilháveis (`unique`), partilháveis que controlam o objeto (`shared`) e partilháveis que não controlam o objeto (`weak`). Experimente a sintaxe e eventuais imposições que surjam no uso dos ponteiros e na classe ponto. Garanta que entendeu os aspetos que estão envolvidos.

c) Construa uma nova função `main` com dois ponteiros de cada tipo: `unique` (u1 e u2), `shared` (s1 e s2) e `weak` (w1 e w2).

*   Inicialize todos os ponteiros de forma que fiquem a apontar para um objeto Ponto, **cada ponteiro a apontar para o seu objeto Ponto**, exceto no caso dos weak pointers, onde tem que cumprir a forma como estes ponteiros adquirem o seu objeto apontado (mas neste caso, ainda assim, cada ponteiro weak aponta para um objeto Ponto diferente).
*   Em cada tipo de ponteiro, experimente fazer uma atribuição (dentro do mesmo tipo: u1 = u2, idem para os restantes dois tipos de ponteiro).
    *   (1) No caso dos ponteiros `unique` teve que forçar a atribuição com `std::move`. Explique porquê e o que acontece ao objeto Ponto apontado pelo ponteiro do lado esquerdo da atribuição. Explique também para que objeto Ponto aponta agora cada um dos ponteiros `unique`.
    *   (2) No caso dos ponteiros `shared`, verifique o que acontece ao objeto apontado pelo ponteiro do lado esquerdo, e verifique o contador de uso através de ambos os ponteiros.
    *   (3) No caso dos ponteiros `weak`, verifique o que acontece aos contadores de uso dos objetos apontados pelos ponteiros em ambos os lados da atribuição.

No final do exercício deverá ter

*   Compreendido os fundamentos básicos de smartpointers `unique`, `shared` e `weak`: o que são, para que servem e como se usam.
*   Compreendido a semântica dos três tipos de smartpointers: `unique`, `smart`, `weak` e respetivos casos de uso.
*   Compreendido a sintaxe envolvida no uso de smartpointers, nomeadamente a vertente em que não são sequer necessários ponteiros raw de forma explícita.

ISEC/DEIS – Engenharia Informática
Programação Orientada a Objetos - 25/26
&lt;page_number&gt;2 / 6&lt;/page_number&gt;

---


## Page 3

2. **MyStringSP – MyString com smart pointers**

Assuma que não existe a classe de biblioteca STL *string* mas que se pretende algo semelhante a ela. Neste exercício pretende-se fazer uma classe **MyStringSP** que represente uma cadeia de caracteres de uma forma parecida ao que a classe *string* da STL faz (obviamente, *não pode* usar aqui a classe `std::string`).

Neste exercício **não pode** usar nenhuma coleção STL. Também **não pode** usar nenhum ponteiro *raw* para gerir o armazenamento dos caracteres. Qualquer ponteiro *raw* que apareça no seu programa será secundário e periférico à classe.

a) Escreva a classe **MyStringSP** com as seguintes características

*   Representa uma cadeia de caracteres de tamanho indeterminado, terminada por '\0'. Pode ser vazia, pequena, ou enorme, sendo a única limitação os recursos existentes na máquina.
*   Os caracteres de um objeto **MyStringSP** pertencem a esse objeto.
    *   Os objetos de **MyString** são inicializados com:
        *   Nada -> fica uma cadeia de caracteres vazia.
        *   Um ponteiro de caracteres -> o objeto fica com uma cópia desses caracteres.
*   É possível obter o tamanho da cadeia de caracteres. Por uma questão de performance, o objeto deverá manter armazenado o tamanho, atualizando-o sempre que a cadeia de caracteres muda.
*   É possível obter a cadeia de caracteres armazenada internamente. No entanto, deve ser salvaguardado o seguinte: o resto do programa pode ver, mas não pode alterar o conteúdo da cadeia de caracteres.
*   É possível obter, através de uma função **at()** o caracter numa determinado posição (que é indicada). A função deve permitir alterar esse caracter sendo usada do lado esquerdo de uma atribuição. A posição indicada é, naturalmente, validada, sendo rejeitados acessos a caracteres que não existem.
*   Deve ser possível adicionar (concatenar) um conjunto de caracteres ao que já existe no objeto, usando para tal a função membro **concat()** que recebe um outro objeto **MyStringSP**.
*   Deve ser possível apagar os caracteres, ficando uma cadeia de caracteres vazia com uma função **clear()**.
*   A atribuição e a cópia de objetos **MyStringSP** deve ser permitida e ter o comportamento habitual.
*   Não são permitidas situações *memory leaks*.

No final do exercício deverá ter

*   Percebido como usar *smart pointers* para gerir uma matriz dinâmica num cenário de composição com recursos dinâmicos
*   Ter uma noção clara acerca de ponteiros *raw* vs. *smart pointers*.

ISEC/DEIS – Engenharia Informática
Programação Orientada a Objetos - 25/26
&lt;page_number&gt;3 / 6&lt;/page_number&gt;

---


## Page 4

3. Clube / Pessoa / Pais com smartpointers

* Constitui uma nova versão do exercício Clube – Pessoa – Pais da ficha 7, usando, desta vez, smartpointers.
* A descrição breve é: refaça o Pais e o Clube de forma a usar smartpointers. Deve ler os pormenores exatos no enunciado abaixo, pois há detalhes que deve ter em atenção.

Classe Pessoa

Trata-se da mesma classe Pessoa que da versão anterior deste exercício. Acrescente o código indicado abaixo ao projeto deste exercício. Não pode acrescentar código a esta classe.

Pessoa.h
```c++
// includes e outras declarações omitidos

class Pessoa {
public:
    Pessoa(string nome, int bi, int nif);
    string getNome() const;
    int getBI() const;
    int getNIF() const;
    void setNome(string nome);
    string descricao() const;
private:
    string nome;
    int bi, nif; // "bi" = "cartão de cidadão"
};
```
Classe Pessoa, descrita por nome, número de bilhete de identidade (BI), e número de contribuinte (NIF), sendo necessário indicar todos estes dados na sua inicialização. Permite obter cada um dos seus dados, e permite atualizar o nome. Permite obter uma string com a descrição do seu conteúdo.

Pessoa.cpp
```c++
// includes e outras declarações omitidos

Pessoa::Pessoa(string _nome, int _bi, int _nif) :
    nome(_nome), bi(_bi), nif(_nif) { }

string Pessoa::getNome() const { return nome; }
int Pessoa::getBI() const { return bi; }
int Pessoa::getNIF() const { return nif; }
void Pessoa::setNome(string _nome) { nome = _nome; }
string Pessoa::descricao() const {
    ostringstream oss;
    oss << nome << " " << bi << " " << nif;
    return oss.str();
}
```

ISEC/DEIS – Engenharia Informática Programação Orientada a Objetos - 25/26 &lt;page_number&gt;4 / 6&lt;/page_number&gt;

---


## Page 5

**Classe Pais**

Esta classe é a dona das pessoas, sendo responsável pela sua criação e destruição. Permite ao resto do programa (por exemplo, o Clube) “ver” as pessoas, mas não partilha o controlo da existência destas. Uma pessoa não pertence a dois países. Se um Pais for copiado, as suas pessoas são “clonadas”.

A classe **Pais** é semelhante ao já feito na ficha 7. Veja o resumo abaixo para não ter de ir buscar a ficha 7 (mas pode ir buscar o .h dessa classe da ficha 7 e adaptar para este exercício para poupar tempo).

*   A inicialização do Pais exige o seu nome. Inicialmente não tem pessoa nenhuma.
*   É possível obter, mas não mudar o nome do país.
*   O Pais permite adicionar uma nova pessoa, a qual é construída no contexto da classe e não fora dela. Para esta operação são indicados os dados da nova pessoa. A operação falha se já existir nesse país uma pessoa com o BI indicado.
*   Permite obter o nome de uma pessoa dado o seu BI.
*   Permite obter a listagem de todas as pessoas numa *string*, uma pessoa por linha.
*   Permite atualizar o nome de uma pessoa dado o seu BI e o novo nome.
*   Permite obter o número de pessoas atualmente existentes.
*   Permite obter o ponteiro para uma pessoa dado o BI. **Não pode ser um ponteiro raw.** Este ponteiro **irá ser usado por outras classes de forma permanente segundo a lógica de agregação, permanecendo o controlo da Pessoa exclusivamente no lado do Pais. A escolha do tipo de ponteiro é importante.**
*   Apagar uma pessoa dado o BI. **Se o resto do programa estiver na posse de um ponteiro para esta pessoa, esse mesmo resto de programa deverá poder perceber que a pessoa já não existe.**
*   Transferir uma pessoa para outro Pais, dados os BI e o Pais destino. A operação falha se no Pais destino já existir esse BI.

**Classe Clube**

Esta classe agrega um conjunto de tamanho indeterminado de Pessoas na lógica de agregação (ou seja, vai usar ponteiros); acede e vê os objetos Pessoa, mas não controla a sua existência. Se um objeto Pessoa deixar de existir estando já registado no Clube, de alguma forma o Clube deve ser capaz de perceber que essa Pessoa deixou de existir. A mesma Pessoa pode estar em dois clubes diferentes. Se um clube for copiado, tanto o original como a cópia partilharão as pessoas (são sócias dos dois clubes).

A classe **Clube** deve ter a funcionalidade que já tinha na versão anterior deste exercício e que se resume abaixo (pode ir buscar o .h desta classe da ficha 7 e adaptar para este exercício para poupar tempo):

*   O Clube é inicializado com o nome. Inicialmente não tem sócio nenhum.
*   Permite adicionar um sócio dado o **ponteiro** para essa pessoa. Não se trata de um ponteiro **raw**. Não pode haver sócios repetidos (mesmo BI).
*   Permite remover um sócio dado o seu BI.
*   Permite obter a lista com os nomes de todos os sócios (um nome por linha)

ISEC/DEIS – Engenharia Informática
Programação Orientada a Objetos - 25/26
&lt;page_number&gt;5 / 6&lt;/page_number&gt;

---


## Page 6

a) Identifique que tipo de smartpointer devem ser usados na sua coleção de pessoas no Pais e no Clube. Nomeadamente, qual destes e onde: unique pointers, shared pointers, weak pointers. Responda a estas questões para o ajudar a decidir:

*   As pessoas são do Pais? E se copiar o Pais? Quero copiar o Pais? Se quiser, devo duplicar as pessoas, ou partilho-as?
*   Quero mostrar as pessoas do Pais ao resto do programa? Se sim, o resto do programa deve conseguir “mandar” tanto nesses objetos como o próprio Pais?
*   O Clube “manda” nas pessoas (é “dono” delas? Ou só as está a “ver”?)

Nesta alínea deve apenas **pensar** e **planear**. O código é pedido apenas na alínea seguinte.

b) Implemente as novas classes Pais e Clube (.h e .cpp + função main) e experimente a sua funcionalidade com algumas operações a partir da função main. Garanta que as classes estão aptas a ser usadas em todas as operações em que um objeto pode ser usado em C++ (por exemplo: ser criado, destruído, copiado, atribuído, etc.).

Nota: O Pais e o Clube não estão limitados a uma quantidade máxima fixa de pessoas. Os ponteiros (smartpointers) para as pessoas são armazenados numa estrutura dinâmica limitada apenas pela memória disponível. Há duas implementações possíveis

*   Uma matriz dinâmica de ponteiros (smartpointers) para pessoas. A matriz dinâmica é, ela própria, gerida por smartpointers
*   Uma coleção de ponteiros (smartpointers) para pessoas

Uma vez que o assunto das coleções já foi abordado, deve ser usada uma coleção para evitar alongar o exercício. Mas em TPC faça também o exercício usando uma matriz dinâmica.

No final do exercício deverá ter

*   Usado smartpointers de vários tipos em contextos razoavelmente complexos.
*   Ter usado smartpointers em contexto de composição em que planeia mais tarde vir a partilhar os objetos.
*   Lidado com uma situação em que uma classe usa, por agregação recursos que pertencem, por composição (dinâmica), a outra classe, e usa smartpointers para implementar o relacionamento de agregação.

ISEC/DEIS – Engenharia Informática
Programação Orientada a Objetos - 25/26
&lt;page_number&gt;6 / 6&lt;/page_number&gt;