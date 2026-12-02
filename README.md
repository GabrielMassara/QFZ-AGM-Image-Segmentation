# Segmentação de Imagem com Grafos

Segmentação de imagens por **zonas quase planas (λ-QFZ)** sobre a **Árvore Geradora
Mínima**, em C++ com OpenCV. Implementa parte de:

> J. Cousty, L. Najman, Y. Kenmochi, S. J. F. Guimarães. *Hierarchical Segmentations with
> Graphs: Quasi-flat Zones, Minimum Spanning Trees, and Saliency Maps*. J. Math. Imaging
> Vis. 60(4): 479-502 (2018).

## Implementado

- Imagem → grafo de 4-adjacência (pixel = vértice). Peso da aresta = distância euclidiana
  BGR (colorida) ou `|p - q|` (cinza).
- Árvore Geradora Mínima por Kruskal, com merge sort e Union-Find feitos à mão.
- λ-QFZ: componentes conexas das arestas da AGM com `peso < λ`.

## Testes

**Variação do λ (colorida)**

![gatoMeme colorido](images/readme/gatoMeme_cor_lambdas.png)

**Variação do λ (escala de cinza)**

![gatoMeme cinza](images/readme/gatoMeme_cinza_lambdas.png)

**Colorida × cinza** (λ do `main`)

![cor vs cinza](images/readme/cor_vs_cinza.png)

**Grafo inteiro × AGM**: mesma segmentação, com metade das arestas.

![grafo vs AGM](images/readme/grafo_vs_agm.png)

**Imagem de baixa qualidade**: as regiões se fundem rápido (efeito de encadeamento).

![gato colorido](images/readme/gato_cor_lambdas.png)
