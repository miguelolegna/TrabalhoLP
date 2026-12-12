#!/bin/sh
# Testes automáticos: cada teste compara um excerto da saída com o esperado.
PASS=0; FAIL=0
V="12 25 30 17 39 10 22 35 14 20"   # vetor de teste
V2="11 11 11 11 11 11 11 11 11 11"

check() { # nome, entrada, texto esperado
    out=$(printf "%b" "$2" | ./programa 2>&1)
    if printf "%s" "$out" | grep -qF -- "$3"; then PASS=$((PASS+1)); echo "OK   $1"
    else FAIL=$((FAIL+1)); echo "FALHOU $1 (esperado: $3)"; fi
}
vec() { echo "$V" | tr ' ' '\n'; }

check "1 soma"        "$(vec)\n1\n0\n"  "Soma: 224"
check "2 minimo"      "$(vec)\n2\n0\n"  "Mínimo: 10"
check "3 div. por 5"  "$(vec)\n3\n0\n"  "25 30 10 35 20"
check "4 cubos"       "$(vec)\n4\n0\n"  "Cubo do primeiro (12): 1728"
check "4 cubo ultimo" "$(vec)\n4\n0\n"  "Cubo do último (20): 8000"
check "5 ordenado"    "$(vec)\n5\n0\n"  "10 12 14 17 20 22 25 30 35 39"
check "6 matriz 2x10" "$(vec)\n6\n0\n"  "Matriz 2x10"
check "8 prod.interno" "$(vec)\n8\n$(echo $V2|tr ' ' '\n')\n0\n" "Produto interno: 2464"
check "9 primos"      "$(vec)\n9\n0\n"  "12 = 2 * 2 * 3"
check "9 primo puro"  "$(vec)\n9\n0\n"  "17 = 17"
check "10 matriz"     "$(vec)\n10\n$(echo $V2|tr ' ' '\n')\n0\n" "Matriz 10x10"
check "11 det = 0"    "$(vec)\n10\n$(echo $V2|tr ' ' '\n')\n11\n0\n" "Determinante: 0"
check "11 sem matriz" "$(vec)\n11\n0\n" "Primeiro tem de gerar a matriz"
check "val. letras"   "abc\n$(vec)\n0\n" "Entrada inválida"
check "val. 5"        "5\n$(vec)\n0\n"   "Entrada inválida"
check "val. 45"       "45\n$(vec)\n0\n"  "Entrada inválida"
check "val. negativo" "-12\n$(vec)\n0\n" "Entrada inválida"
check "val. decimal"  "12.5\n$(vec)\n0\n" "Entrada inválida"
check "val. vazio"    "\n$(vec)\n0\n"    "Entrada inválida"
check "opcao invalida" "$(vec)\nxyz\n0\n" "Opção inválida"
check "opcao 99"      "$(vec)\n99\n0\n"  "Opção inválida"
check "opcao 7 ajuda" "$(vec)\n7\n0\n"   "AJUDA"
check "sair"          "$(vec)\n0\n"      "A sair"
out=$(./programa --help); echo "$out" | grep -qF "AJUDA" && { PASS=$((PASS+1)); echo "OK   --help"; } || { FAIL=$((FAIL+1)); echo "FALHOU --help"; }
echo "$PASS passaram, $FAIL falharam"; [ $FAIL -eq 0 ]
