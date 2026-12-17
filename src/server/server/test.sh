#!/usr/bin/env bash
# Tests de l'API /game. Le serveur doit déjà tourner.
# Usage : bash test_server.sh [url_de_base]   (défaut : http://127.0.0.1:8080)

BASE="${1:-http://127.0.0.1:8080}"
TMP=$(mktemp)
trap 'rm -f "$TMP"' EXIT
pass=0; fail=0
body=""

ok()    { printf '  \e[32mOK\e[0m    %s\n' "$1"; ((pass++)); }
echec() { printf '  \e[31mÉCHEC\e[0m %s\n' "$1"; ((fail++)); }

# check <description> <méthode> <chemin> <statut attendu> [corps envoyé] [extrait attendu]
check() {
    local desc="$1" method="$2" path="$3" expected="$4" data="$5" needle="$6"
    local args=(-s -m 5 -o "$TMP" -w '%{http_code}' -X "$method")
    [[ -n "$data" ]] && args+=(-H 'Content-Type: application/json' --data "$data")
    local status
    : > "$TMP"
    status=$(curl "${args[@]}" "$BASE$path")
    body=$(tr -d ' \n' < "$TMP")
    if [[ "$status" == "$expected" && ( -z "$needle" || "$body" == *"$needle"* ) ]]; then
        ok "$desc -> $status"
    else
        echec "$desc -> $status (attendu $expected${needle:+, contenant $needle})  $body"
    fi
}

if ! curl -s -m 5 -o /dev/null "$BASE/"; then
    echo "Serveur injoignable sur $BASE : lancez-le d'abord." >&2
    exit 2
fi

echo "== Création et démarrage"
check "créer une partie" POST /game 201 '{}' '"id":'
ID=$(sed -n 's/.*"id":\([0-9]*\).*/\1/p' <<< "$body")
if [[ -z "$ID" ]]; then
    echo "Pas d'identifiant de partie, arrêt." >&2
    exit 1
fi
G="/game/$ID"

check "joueur 1 rejoint"          PATCH "$G"       204 '{"action":"join"}'
check "start avec un seul joueur" PATCH "$G"       400 '{"action":"start"}'
check "joueur 2 rejoint"          PATCH "$G"       204 '{"action":"join"}'
check "démarrer"                  PATCH "$G"       204 '{"action":"start"}'
check "rejoindre après le début"  PATCH "$G"       400 '{"action":"join"}'
check "partie inconnue"           GET   /game/9999 404

echo "== Tour de jeu"
check "pas ton tour"        PATCH "$G" 403 '{"action":"rotate","player":1}'
check "move avant insert"   PATCH "$G" 400 '{"action":"move","player":0,"i":0,"j":0}'
check "tourner la plaque"   PATCH "$G" 204 '{"action":"rotate","player":0}'
check "insérer en (0,1)"    PATCH "$G" 204 '{"action":"insert","player":0,"i":0,"j":1}'

check "lire l'état" GET "$G" 200 "" '"players":[['
read -r I J <<< "$(sed -n 's/.*"players":\[\[\([0-9]*\),\([0-9]*\).*/\1 \2/p' <<< "$body")"
check "déplacement sur place ($I,$J)" PATCH "$G" 204 "{\"action\":\"move\",\"player\":0,\"i\":$I,\"j\":$J}"

echo "== État final"
check "joueur courant = 1" GET "$G" 200 "" '"currentPlayer":1'
check "phase = 0"          GET "$G" 200 "" '"phase":0'

# Compte les éléments du tableau "grid" (virgules au premier niveau)
cases=$(awk '{
    start = index($0, "\"grid\":[")
    if (!start) { print 0; exit }
    s = substr($0, start + 8); depth = 0; n = 1
    for (k = 1; k <= length(s); k++) {
        c = substr(s, k, 1)
        if (c == "[" || c == "{") depth++
        else if (c == "]" || c == "}") { if (depth == 0) break; depth-- }
        else if (c == "," && depth == 0) n++
    }
    print n
}' <<< "$body")
if [[ "$cases" == 49 ]]; then ok "49 cases"; else echec "cases : $cases (attendu 49)"; fi

echo
echo "Réussis : $pass   Échoués : $fail"
[[ $fail -eq 0 ]]