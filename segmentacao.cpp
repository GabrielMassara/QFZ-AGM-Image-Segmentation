#include <iostream>

// imports opencv
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
using namespace std;
using namespace cv;

int main() {
	string image_path = samples::findFile("images/gato.jpg");
    Mat imagemColorida = imread(image_path, IMREAD_COLOR);
    Mat imagemEscalaCinza = imread(image_path, IMREAD_GRAYSCALE);
 
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        std::cout << "Could not read the image: " << image_path << std::endl;
        return 1;
    }
 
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
    
    int k = waitKey(0);
    cout << "+--------------------------+" << endl;

    imshow("Display window", imagemEscalaCinza);
    // pego a quantidade de linhas e colunas da imagem em preto e branco (pixeis)
    cout << "Dados da imagem escalas cinza" << endl;
    cout << "Largura: " << imagemEscalaCinza.cols << "\n";
    cout << "Altura: " << imagemEscalaCinza.rows << "\n";

    // pega pixel 0, 0 da imagem imagemEscalaCinza
    int pixelEscalaCinza = imagemEscalaCinza.at<uchar>(0, 0);
    cout << "pixel (0,0): " << pixelEscalaCinza << endl;

    k = waitKey(0);


}
