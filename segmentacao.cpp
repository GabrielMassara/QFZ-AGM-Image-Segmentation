#include <iostream>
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

double calcularPesoColorido(Vec3b u, Vec3b v) {
    // Calcula a distância euclidiana entre as cores BGR: raiz quadrada da soma dos quadrados das diferenças de cada canal
    return sqrt(
        pow(u[0] - v[0], 2) +
        pow(u[1] - v[1], 2) +
        pow(u[2] - v[2], 2)
    );
}

void funcaoImagemColorida(Mat imagemColorida) {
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

    int k = waitKey(0);
}

void funcaoImagemEscalasCinza(Mat imagemEscalaCinza) {
    imshow("Display window", imagemEscalaCinza);
    // pego a quantidade de linhas e colunas da imagem em preto e branco (pixeis)
    cout << "Dados da imagem escalas cinza" << endl;
    cout << "Largura: " << imagemEscalaCinza.cols << "\n";
    cout << "Altura: " << imagemEscalaCinza.rows << "\n";

    // pega pixel 0, 0 da imagem imagemEscalaCinza
    int pixelEscalaCinza = imagemEscalaCinza.at<uchar>(0, 0);
    cout << "pixel (0,0): " << pixelEscalaCinza << endl;

    int k = waitKey(0);
}

int main() {
	string image_path = samples::findFile("images/simples3x3.png");
    Mat imagemColorida = imread(image_path, IMREAD_COLOR);
    Mat imagemEscalaCinza = imread(image_path, IMREAD_GRAYSCALE);
 
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        std::cout << "Could not read the image: " << image_path << std::endl;
        return 1;
    }
 
    funcaoImagemColorida(imagemColorida);

    cout << "+--------------------------+" << endl;

    funcaoImagemEscalasCinza(imagemEscalaCinza);
}

