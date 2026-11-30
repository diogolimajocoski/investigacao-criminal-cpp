# Sistema de Investigação Criminal

Projeto em C++ desenvolvido para a disciplina de **Algoritmos e Programação de Computadores II** (Prof. Me. João Victor Duda do Amaral).

## Estrutura do Projeto

```text
sistema_investigacao/
├── .vscode/
│   └── tasks.json                  # Tarefas de compilação no VS Code (Ctrl+Shift+B)
├── include/
│   ├── modelos.h                   # Structs (Pessoa, Ocorrencia, Evidencia), limites e enums
│   ├── cadastros.h                 # Assinaturas de cadastros e validações
│   ├── consultas.h                 # Assinaturas de buscas (sequencial, binária, multicritério)
│   ├── ordenacao.h                 # Assinaturas de Insertion Sort e Merge Sort
│   ├── recursao.h                  # Assinaturas das análises recursivas
│   └── simulacao.h                 # Gerador automático de dados e relatório de desempenho
├── src/
│   ├── main.cpp                    # Menu principal
│   ├── cadastros.cpp               # Validações e inserções
│   ├── consultas.cpp               # Busca sequencial, binária, multicritério e listagens
│   ├── ordenacao.cpp               # Insertion Sort, Merge Sort e contagem de métricas
│   ├── recursao.cpp                # Análise recursiva da rede de evidências e estatísticas
│   └── simulacao.cpp               # Gerador de dados de teste e comparação de desempenho
├── tests/
│   └── testes_automatizados.cpp    # Testes automatizados (validação, busca, ordenação, recursão)
└── build/                          # Executáveis gerados na compilação
