#!/usr/bin/env python3
"""Importation EcoBots -> GitHub Issues via GitHub Actions, Python standard uniquement.

DRY_RUN=true : affiche uniquement les 68 issues prévues (aucune écriture).
DRY_RUN=false: crée les labels manquants et les issues absentes.
Rejouable : vérifie les titres existants (issues ouvertes ET fermées).
"""
import json
import os
import pathlib
import sys
import time
import urllib.error
import urllib.parse
import urllib.request

ROOT = pathlib.Path(__file__).resolve().parents[1]
ISSUES_FILE = ROOT / "data" / "issues_ecobots.json"
DRY_RUN = os.environ.get("DRY_RUN", "true").strip().lower() not in ("false", "0", "no")
REPOSITORY = os.environ.get("GITHUB_REPOSITORY", "").strip()
TOKEN = os.environ.get("GITHUB_TOKEN", "").strip()
ASSIGNEES = {
    "matheo": os.environ.get("GH_MATHEO", "").strip(),
    "ambroise": os.environ.get("GH_AMBROISE", "").strip(),
    "jenushanth": os.environ.get("GH_JENUSHANTH", "").strip(),
    "ethan": os.environ.get("GH_ETHAN", "").strip(),
}
LABELS = {
    "equipe:matheo": ("DB2777", "Responsable prevu : Matheo"),
    "equipe:ambroise": ("D97706", "Responsable prevu : Ambroise"),
    "equipe:jenushanth": ("16A34A", "Responsable prevu : Jenushanth"),
    "equipe:ethan": ("2563EB", "Responsable prevu : Ethan"),
    "equipe:collectif": ("64748B", "Toute l'equipe"),
    "module:simulation": ("F9A8D4", "Grille, reserve, generation de dechets"),
    "module:drone": ("FCD34D", "Pilotage et detection"),
    "module:robot": ("86EFAC", "Ramassage, transport et depot"),
    "module:interface": ("93C5FD", "Console et main.c"),
    "module:collectif": ("CBD5E1", "Taches communes"),
    "phase:conception": ("F8B4F8", "Conception et interfaces"),
    "phase:developpement": ("8DD6F0", "Programmation C"),
    "phase:tests": ("FBBF24", "Tests et validation"),
    "phase:extension": ("C4B5FD", "Fonctionnalite bonus"),
    "phase:rapport": ("B9E6AA", "Rapport final"),
    "phase:soutenance": ("FDBA74", "Preparation de l'oral"),
}


def api(method, path, payload=None):
    url = "https://api.github.com" + path
    data = None if payload is None else json.dumps(payload, ensure_ascii=False).encode("utf-8")
    headers = {
        "Accept": "application/vnd.github+json",
        "Authorization": "Bearer " + TOKEN,
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "EcoBots-import-issues/1.0",
    }
    if data is not None:
        headers["Content-Type"] = "application/json"
    for attempt in range(5):
        req = urllib.request.Request(url, data=data, headers=headers, method=method)
        try:
            with urllib.request.urlopen(req, timeout=30) as resp:
                response = resp.read()
                return json.loads(response) if response else {}
        except urllib.error.HTTPError as error:
            text = error.read().decode("utf-8", errors="replace")
            retry = error.code in (403, 429, 500, 502, 503, 504) and attempt < 4
            if not retry:
                raise RuntimeError(f"GitHub HTTP {error.code} pour {method} {path}: {text[:450]}") from error
            wait = error.headers.get("Retry-After")
            try:
                seconds = min(max(float(wait), 2), 120) if wait else min(15 * (2**attempt), 120)
            except ValueError:
                seconds = min(15 * (2**attempt), 120)
            print(f"API HTTP {error.code}; nouvel essai apres {seconds:.0f} secondes", flush=True)
            time.sleep(seconds)
        except urllib.error.URLError as error:
            if attempt >= 4:
                raise RuntimeError(f"Connexion GitHub indisponible: {error}") from error
            time.sleep(8 * (attempt + 1))
    raise RuntimeError("Nombre de tentatives API epuise")


def all_pages(path):
    page = 1
    while True:
        sep = "&" if "?" in path else "?"
        batch = api("GET", path + sep + "per_page=100&page=" + str(page))
        if not isinstance(batch, list):
            raise RuntimeError("Reponse GitHub inattendue")
        yield from batch
        if len(batch) < 100:
            return
        page += 1


def main():
    issues = json.loads(ISSUES_FILE.read_text(encoding="utf-8"))
    if len(issues) != 68 or len(set(i["title"] for i in issues)) != 68:
        raise RuntimeError("Donnees invalides: 68 titres uniques attendus")
    print(f"EcoBots : {len(issues)} issues prevues, mode {'APERÇU' if DRY_RUN else 'CREATION'}", flush=True)
    if DRY_RUN:
        for item in issues:
            print(f"[APERCU] {item['title']} | {item['owner_name']} | {item['due_date']}")
        print("AUCUNE issue creee. Relancer avec dry_run=false pour creer les tickets.")
        return
    if not REPOSITORY or "/" not in REPOSITORY or not TOKEN:
        raise RuntimeError("Variables GITHUB_REPOSITORY et GITHUB_TOKEN requises (via GitHub Actions)")
    repo_path = "/repos/" + "/".join(urllib.parse.quote(p, safe="") for p in REPOSITORY.split("/", 1))
    existing_titles = {i["title"] for i in all_pages(repo_path + "/issues?state=all") if "pull_request" not in i}
    print(f"Issues preexistantes dans {REPOSITORY} : {len(existing_titles)}", flush=True)
    existing_labels = {i["name"] for i in all_pages(repo_path + "/labels")}
    required_labels = {label for issue in issues for label in issue["labels"]}
    for label in sorted(required_labels - existing_labels):
        color, description = LABELS[label]
        api("POST", repo_path + "/labels", {"name": label, "color": color, "description": description})
        print(f"Label cree : {label}", flush=True)
        time.sleep(1.6)
    count_created, count_skipped = 0, 0
    for item in issues:
        title = item["title"]
        if title in existing_titles:
            print(f"[EXISTANT] {title}", flush=True)
            count_skipped += 1
            continue
        payload = {"title": title, "body": item["body"], "labels": item["labels"]}
        assignee = ASSIGNEES.get(item["owner_key"], "")
        if assignee:
            payload["assignees"] = [assignee]
        created = api("POST", repo_path + "/issues", payload)
        print(f"[CREE] {title}: {created.get('html_url','')}", flush=True)
        existing_titles.add(title)
        count_created += 1
        time.sleep(1.6)  # evite la creation trop rapide et les limites secondaires de GitHub
    print(f"TERMINE : {count_created} creees, {count_skipped} deja presentes.", flush=True)


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print("ERREUR :", exc, file=sys.stderr, flush=True)
        sys.exit(1)
