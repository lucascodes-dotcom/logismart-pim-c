# LogiSmart — PIM II

Simulador de entregas em C para o curso de Análise e Desenvolvimento de Sistemas da UNIP. Usa vetores de registros e matrizes para acompanhar até 100 entregas em 10 rotas.

## Experimente em dois minutos

1. Abra a opção **6**. A rota 1 começa com uma entrega concluída e 100% de sucesso.
2. Na opção **1**, cadastre uma entrega na rota 1 com frete de R$ 12,50. O código será 1004. Agora o sucesso da rota é de 50%.
3. Consulte a rota 1 na opção **7**. Use a opção **3** para mudar o status de 1004 para entregue (1).
4. Consulte **6** novamente. A rota volta a 100%. O relatório geral (opção **4**) passa a mostrar R$ 133,00 de faturamento.

A taxa de sucesso divide as entregas concluídas pelo total da rota, incluindo pendências e ocorrências. O faturamento soma somente fretes concluídos, em centavos. Os valores aceitam vírgula ou ponto, com até duas casas decimais e sem separador de milhar.

## Compilação e testes

Use GCC com C11. Os testes de integração também exigem Python 3.

    gcc -std=c11 -Wall -Wextra -Werror logismart_pim_corrigido.c -o logismart
    ./logismart
    python -m unittest -v

No Windows, execute .\logismart.exe após a compilação.

## Escopo

A opção **2** lista todos os registros. A matriz semanal da opção **5** é um exemplo independente, pois o cadastro não registra o dia da semana. Os três registros iniciais são fictícios. Toda alteração fica em memória até o programa encerrar.
