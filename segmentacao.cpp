#include <iostream>
#include <cstdlib>
#include <vector>

// imports opencv
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
using namespace std;
using namespace cv;

// struct para a aresta. Recebe dois vertices e possui um peso
struct Aresta {
    int u;
    int v;
    double peso;
};

// struct do grafo. Ele possui um vetor de arestas
struct Grafo {
    int numeroVertices;
    vector<Aresta> arestas;
};

// estrutura para agruparmos vertices e podermos pesquisar a qual grupo um v pertence
// inicialmente temos v grupos, cada grupo tendo o seu proprio vertice individual
struct UnionFind {
    vector<int> pai;

    UnionFind(int n) {
        pai.resize(n);

        for (int i = 0; i < n; i++) {
            pai[i] = i;
        }
    }


    // consulta o grupo de u
    int find(int u) {
        // se for pai de si mesmo
        if (pai[u] == u) {
            return u;
        }

        return find(pai[u]);
    }

    // une dois v
    void unir(int u, int v) {
        int raizU = find(u);
        int raizV = find(v);

        if (raizU != raizV) {
            pai[raizV] = raizU;
        }
    }
};

// junta duas metades ja ordenadas do vetor: [inicio, meio] e [meio + 1, fim]
void intercalar(vector<Aresta>& vetor, vector<Aresta>& auxiliar, int inicio, int meio, int fim) {
    // copia o trecho para o auxiliar, pois o vetor vai ser sobrescrito
    for (int i = inicio; i <= fim; i++) {
        auxiliar[i] = vetor[i];
    }

    int esquerda = inicio;
    int direita = meio + 1;
    int posicao = inicio;

    // enquanto as duas metades tiverem arestas, pega a de menor peso
    while (esquerda <= meio && direita <= fim) {
        // em caso de empate pega a da esquerda, mantendo a ordem original
        if (auxiliar[esquerda].peso <= auxiliar[direita].peso) {
            vetor[posicao] = auxiliar[esquerda];
            esquerda++;
        } else {
            vetor[posicao] = auxiliar[direita];
            direita++;
        }

        posicao++;
    }

    // copia as arestas que sobraram na metade da esquerda
    // as que sobram na direita ja estao na posicao correta do vetor
    while (esquerda <= meio) {
        vetor[posicao] = auxiliar[esquerda];
        esquerda++;
        posicao++;
    }
}

// divide o vetor ao meio, ordena cada metade e depois junta as duas
void mergeSort(vector<Aresta>& vetor, vector<Aresta>& auxiliar, int inicio, int fim) {
    // um trecho vazio ou com apenas uma aresta ja esta ordenado
    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;

    mergeSort(vetor, auxiliar, inicio, meio);
    mergeSort(vetor, auxiliar, meio + 1, fim);
    intercalar(vetor, auxiliar, inicio, meio, fim);
}

// ordena as arestas em ordem crescente de peso usando merge sort, O(E log E)
vector<Aresta> ordenaCrescente(vector<Aresta> vetor) {
    // criado uma unica vez e reaproveitado em todas as intercalacoes
    vector<Aresta> auxiliar(vetor.size());

    int ultimaPosicao = static_cast<int>(vetor.size()) - 1;
    mergeSort(vetor, auxiliar, 0, ultimaPosicao);

    return vetor;
}

Grafo kruskal(Grafo grafo) {
    Grafo agm(grafo.numeroVertices);

    UnionFind uf(grafo.numeroVertices);

    vector<Aresta> arestasOrdenadas = ordenaCrescente(grafo.arestas);

    for (const Aresta& aresta : arestasOrdenadas) {
        if(uf.find(aresta.u) != uf.find(aresta.v)) {
            agm.arestas.push_back(aresta);
            uf.unir(aresta.u, aresta.v);
        }

        if(agm.arestas.size() == (grafo.numeroVertices-1)) {
            break;
        }
    }

    return agm;

}

vector<int> segmentarComQuaziFlatZones(Grafo grafo, double lambda) {
    UnionFind uf(grafo.numeroVertices);

    // Percorre todas as arestas do grafo
    for (const Aresta& aresta : grafo.arestas) {

        // Equação 1 do artigo. Verifica se o peso é menor que o limiar do lambda
        if (aresta.peso < lambda) {
            uf.unir(aresta.u, aresta.v);
        }
    }

    // Identifica a componente de cada vértice
    vector<int> rotulos(grafo.numeroVertices);

    for (int i = 0; i < grafo.numeroVertices; i++) {
        rotulos[i] = uf.find(i);
    }

    return rotulos;
}

Mat visualizarRotulos(vector<int> rotulos, int largura, int altura) {

    // Cria uma imagem vazia
    Mat imagemSegmentada(altura, largura, CV_8UC3);

    // Vetor que armazena as cores associadas aos rotulos
    vector<Vec3b> cores(rotulos.size());

    // Gera cores aleatorias
    for (int i = 0; i < rotulos.size(); i++) {
        cores[i] = Vec3b(
            rand() % 256,
            rand() % 256,
            rand() % 256
        );
    }

    // Percorre todos os pixels
    for (int linha = 0; linha < altura; linha++) {
        for (int coluna = 0; coluna < largura; coluna++) {

            int vertice = linha * largura + coluna;

            // verifica qual o rotulo dquele vertice
            int rotulo = rotulos[vertice];

            // define a cor daquele pixel
            imagemSegmentada.at<Vec3b>(linha, coluna) = cores[rotulo];
        }
    }

    return imagemSegmentada;
}

double calcularPesoColorido(Vec3b u, Vec3b v) {
    // Calcula a distância euclidiana entre as cores BGR: raiz quadrada da soma dos quadrados das diferenças de cada canal
    return sqrt(
        pow(u[0] - v[0], 2) +
        pow(u[1] - v[1], 2) +
        pow(u[2] - v[2], 2)
    );
}

int contarDiferentes(vector<int> rotulos) {
    vector<int> encontrados;

    for (int rotulo : rotulos) {
        bool existe = false;
        // verifica se o elemento ja tinha sido encontrado
        for (int encontrado : encontrados) {
            if (rotulo == encontrado) {
                existe = true;
            }
        }
        // se for a primeira vez sendo encontrado adiciona no vetor dos achados
        if (!existe) {
            encontrados.push_back(rotulo);
        }
    }

    return encontrados.size();
}

void funcaoImagemColorida(Mat imagemColorida, double lambda) {
    imshow("Display window", imagemColorida);

    // pego a quantidade de linhas e colunas da imagem (pixeis)
    cout << "Dados da imagem colorida" << endl;
    cout << "Largura: " << imagemColorida.cols << "\n";
    cout << "Altura: " << imagemColorida.rows << "\n";

    // pega o pixel 0,0 da imagem colorida
    Vec3b pixel = imagemColorida.at<Vec3b>(0, 0);
    int azul = pixel[0];
    int verde = pixel[1];
    int vermelho = pixel[2];

    cout << "pixel (0,0): " << vermelho << ", " << verde << ", " << azul << endl;

    // Criar grafo com base na imagem
    // Cada v é um pixel, e as arestas sao as adjacencias dos pixeis
    Grafo grafoColorido;
    grafoColorido.numeroVertices = (imagemColorida.cols * imagemColorida.rows); // qtd de vertices = qtd de pixeis na horizontal X qtd de pixeis na vertical

    // Percorre cada linha da imagem, do primeiro ao último pixel.
    for (int linha = 0; linha < imagemColorida.rows; ++linha) {
        // Percorre cada coluna da linha atual.
        for (int coluna = 0; coluna < imagemColorida.cols; ++coluna) {

            // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice
            const int vertice = linha * imagemColorida.cols + coluna;

            // Obtém a cor do pixel atual no formato BGR.
            const Vec3b pixelAtual = imagemColorida.at<Vec3b>(linha, coluna);

            // se tiver um pixel a direita cria uma aresta entre os dois pixels
            if (coluna + 1 < imagemColorida.cols) {
                const Vec3b pixelDireita = imagemColorida.at<Vec3b>(linha, coluna + 1);
                grafoColorido.arestas.push_back({
                    vertice,
                    vertice + 1,
                    // O peso representa a diferença de cor entre os pixels e quanto maior a diferença, maior será o peso da aresta
                    calcularPesoColorido(pixelAtual, pixelDireita)
                });
            }

            // Se tiver um pixel abaixo cria uma aresta entre os dois pixels
            if (linha + 1 < imagemColorida.rows) {
                const Vec3b pixelAbaixo = imagemColorida.at<Vec3b>(linha + 1, coluna);
                grafoColorido.arestas.push_back({
                    vertice,
                    vertice + imagemColorida.cols,
                    // calcula a diferença de cor entre o pixel atual e o de baixo
                    calcularPesoColorido(pixelAtual, pixelAbaixo)
                });
            }
        }
    }

    cout << "Vertices: " << grafoColorido.numeroVertices << endl;
    cout << "Arestas: " << grafoColorido.arestas.size() << endl;

    // executa kruskal para pegar a AGM
    Grafo agmColorido = kruskal(grafoColorido);

    // chama a funcao de segmentacao
    vector<int> rotulos = segmentarComQuaziFlatZones(agmColorido, lambda);

    // verifica quantas regioes diferentes encontramos
    int qtdRegioesDiferentes = contarDiferentes(rotulos);
    cout << "Quantidade de regioes: " << qtdRegioesDiferentes << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentada = visualizarRotulos(rotulos, imagemColorida.cols, imagemColorida.rows);
    // Exibe a imagem segmentada
    imshow("Imagem Colorida Segmentada", imagemSegmentada);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_colorida.png", imagemSegmentada);

    int k = waitKey(0);
}

void funcaoImagemEscalasCinza(Mat imagemEscalaCinza, double lambda) {
    imshow("Display window", imagemEscalaCinza);
    // pego a quantidade de linhas e colunas da imagem em preto e branco (pixeis)
    cout << "Dados da imagem escalas cinza" << endl;
    cout << "Largura: " << imagemEscalaCinza.cols << "\n";
    cout << "Altura: " << imagemEscalaCinza.rows << "\n";

    // pega pixel 0, 0 da imagem imagemEscalaCinza
    int pixelEscalaCinza = imagemEscalaCinza.at<uchar>(0, 0);
    cout << "pixel (0,0): " << pixelEscalaCinza << endl;

    Grafo grafo;
    grafo.numeroVertices = (imagemEscalaCinza.rows * imagemEscalaCinza.cols);

    // Criar grafo com base na imagem
    // Cada v é um pixel, e as arestas sao as adjacencias dos pixeis
    // Percorre cada linha da imagem, do primeiro ao último pixel.
    for (int linha = 0; linha < imagemEscalaCinza.rows; ++linha) {
        // Percorre cada coluna da linha atual
        for (int coluna = 0; coluna < imagemEscalaCinza.cols; ++coluna) {
            // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice
            const int vertice = linha * imagemEscalaCinza.cols + coluna;

            // Obtém o valor do pixel atual em escala de cinza.
            const uchar pixelAtual = imagemEscalaCinza.at<uchar>(linha, coluna);

            // se tiver um pixel a direita cria uma aresta entre os dois pixels
            if (coluna + 1 < imagemEscalaCinza.cols) {
                const uchar pixelDireita = imagemEscalaCinza.at<uchar>(linha, coluna + 1);
                grafo.arestas.push_back({
                    vertice,
                    vertice + 1,
                    // O peso representa a diferença entre os valores de cinza dos pixels
                    static_cast<double>(abs(
                        static_cast<int>(pixelAtual) - static_cast<int>(pixelDireita)
                    ))
                });
            }

            // Se tiver um pixel abaixo cria uma aresta entre os dois pixels
            if (linha + 1 < imagemEscalaCinza.rows) {
                const uchar pixelAbaixo = imagemEscalaCinza.at<uchar>(linha + 1, coluna);
                grafo.arestas.push_back({
                    vertice,
                    vertice + imagemEscalaCinza.cols,
                    // calcula a diferença entre os valores de cinza do pixel atual e o de baixo
                    static_cast<double>(abs(
                        static_cast<int>(pixelAtual) - static_cast<int>(pixelAbaixo)
                    ))
                });
            }
        }
    }

    cout << "Vertices: " << grafo.numeroVertices << endl;
    cout << "Arestas: " << grafo.arestas.size() << endl;

    // executa kruskal para pegar a AGM
    Grafo agmEscalaCinza = kruskal(grafo);

    // chama a funcao de segmentacao
    vector<int> rotulos = segmentarComQuaziFlatZones(agmEscalaCinza, lambda);

    // verifica quantas regioes diferentes encontramos
    int qtdRegioesDiferentes = contarDiferentes(rotulos);
    cout << "Quantidade de regioes: " << qtdRegioesDiferentes << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentada = visualizarRotulos(rotulos, imagemEscalaCinza.cols, imagemEscalaCinza.rows);
    // Exibe a imagem segmentada
    imshow("Imagem Colorida Segmentada", imagemSegmentada);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_colorida.png", imagemSegmentada);

    int k = waitKey(0);
}

int main() {
	string image_path = samples::findFile("images/gatoMeme.jpeg");
    Mat imagemColorida = imread(image_path, IMREAD_COLOR);
    Mat imagemEscalaCinza = imread(image_path, IMREAD_GRAYSCALE);
 
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        std::cout << "Could not read the image: " << image_path << std::endl;
        return 1;
    }

    // 21 ficou bom para colorida
    // 5 para preta e branco
    double lambdaColorido = 21;
    double lambdaPretoBranco = 5;
 
    funcaoImagemColorida(imagemColorida, lambdaColorido);

    cout << "+--------------------------+" << endl;

    funcaoImagemEscalasCinza(imagemEscalaCinza, lambdaPretoBranco);
}

