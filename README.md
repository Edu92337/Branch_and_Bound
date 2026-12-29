# Branch_and_Bound

Branch and Bound em C++ para o Problema do Caixeiro Viajante (TSP).

Em cada nó, o Problema de Atribuição é resolvido com o algoritmo húngaro, e o custo obtido é o limite inferior. Se a solução tiver subtours, o menor deles é escolhido e cada filho proíbe um dos seus arcos.

## Como usar

```bash
make
./bnb <instancia> <modo> [upper_bound]
```

| Modo | Estratégia | Próximo nó explorado |
|:---:|---|---|
| 0 | DFS (busca em profundidade) | o último inserido |
| 1 | BFS (busca em largura) | o primeiro inserido |
| 2 | BBS (melhor limite primeiro) | o de menor limite inferior |

O `upper_bound` é opcional. Exemplo:

```bash
./bnb Instancias/bayg29.tsp 0 1611
```

## Resultados

Tempo médio de 10 execuções, em segundos, com upper bound inicial igual ao ótimo + 1. O custo encontrado foi o ótimo em todas as instâncias.

| Instância | Custo | BFS (s) | DFS (s) | BBS (s) |
|---|---:|---:|---:|---:|
| bayg29 | 1610 | 0,226 | 0,224 | 0,245 |
| bays29 | 2020 | 0,839 | 0,804 | 0,911 |
| burma14 | 3323 | 0,563 | 0,540 | 0,641 |
| fri26 | 937 | 3,423 | 3,105 | 3,795 |
| gr17 | 2085 | 68,934 | 55,982 | 82,538 |
| gr21 | 2707 | 0,003 | 0,003 | 0,003 |
| gr24 | 1272 | 0,118 | 0,111 | 0,131 |
| ulysses16 | 6859 | 11,104 | 10,535 | 12,959 |

O DFS foi o mais rápido e o BBS o mais lento em todas as instâncias, exceto na gr21, em que os três levam cerca de 0,003 s.

Testes feitos em um Intel Core i5-13450HX, com g++ 13.4 e `-O3`. Para repetir:

```bash
bash runBenchmark.sh
```

A tabela é gravada em `output.txt`.
