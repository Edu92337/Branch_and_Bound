#!/bin/bash
# Roda cada instância nos 3 modos e grava em output.txt a média dos tempos
# Uso: bash runBenchmark.sh
make || exit 1

export LC_ALL=C # ponto como separador decimal

repeticoes=${REPETICOES:-10}
memoria=${MEMORIA:-2000000}  # KB por execução (2 GB)
saida=./output.txt

# Valor ótimo de cada instância
declare -A otimo=(
	[bayg29]=1610
	[bays29]=2020
	[burma14]=3323
	[fri26]=937
	[gr17]=2085
	[gr21]=2707
	[gr24]=1272
	[ulysses16]=6859
)

# Roda uma instância em um modo e guarda o resultado em $media e $custo
# Se uma execução falhar (ex.: falta de memória), desiste das outras repetições
rodar() {
	local instance=$1 modo=$2 ub=$3 tempos="" resultado status i

	for ((i = 1; i <= repeticoes; i++)); do
		resultado=$( (ulimit -v "$memoria"; ulimit -c 0; exec ./bnb "$instance" "$modo" "$ub") 2>/dev/null )
		status=$?

		if [ $status -ne 0 ]; then
			media="falhou"
			return
		fi

		custo=$(echo "$resultado" | head -n 1)
		tempos+="$(echo "$resultado" | awk '/^Tempo:/ {print $2}') "
	done

	media=$(echo "$tempos" | awk '{for (i = 1; i <= NF; i++) s += $i; printf "%.6f", s / NF}')
}

linha="%-12s %10s %12s %12s %12s\n"
printf "$linha" "instancia" "custo" "bfs(s)" "dfs(s)" "bbs(s)" >> "$saida"

for instance in Instancias/*.tsp; do
	nome=$(basename "$instance" .tsp)

	if [ -z "${otimo[$nome]}" ]; then
		echo "Sem valor ótimo para $nome, pulando"
		continue
	fi

	ub=$((${otimo[$nome]} + 1)) # upper bound inicial = ótimo + 1
	custo="-"

	echo "Processando $nome (upper bound = $ub, $repeticoes repetições)"
	rodar "$instance" 1 "$ub"; bfs=$media; echo "  bfs: $bfs"
	rodar "$instance" 0 "$ub"; dfs=$media; echo "  dfs: $dfs"
	rodar "$instance" 2 "$ub"; bbs=$media; echo "  bbs: $bbs"

	printf "$linha" "$nome" "$custo" "$bfs" "$dfs" "$bbs" >> "$saida"
done

echo "-" >> "$saida"
