import sys
import json

sys.stdout.reconfigure(encoding="utf-8")
sys.stderr.reconfigure(encoding="utf-8")


def generate_checklist(data):
    checklist = []
    reasons = []
    priority = "NORMALE"

    temp = data["temperature"]
    pression = data["pression"]
    maint = data["maintenances"]
    statut = data["statut"]
    jours = data["jours"]
    risk = data["risk"]

    if temp > 90:
        checklist.append("Vérifier le système de refroidissement moteur")
        checklist.append("Contrôler le niveau du liquide de refroidissement")
        reasons.append("température moteur élevée")
        priority = "ELEVEE"

    if pression < 40:
        checklist.append("Contrôler le circuit d'huile")
        checklist.append("Inspecter les fuites éventuelles")
        reasons.append("pression d'huile faible")
        priority = "ELEVEE"

    if maint > 5:
        checklist.append("Inspecter les composants déjà souvent réparés")
        checklist.append("Consulter l'historique des interventions")
        reasons.append("nombre de maintenances élevé")

    if jours > 60:
        checklist.append("Planifier une maintenance préventive complète")
        reasons.append("dernière maintenance ancienne")

    if "maintenance" in statut.lower():
        checklist.append("Tester les éléments réparés")
        checklist.append("Valider la sécurité avant remise en service")
        reasons.append("bateau en maintenance")

    if risk.upper() == "ELEVE":
        checklist.append("Bloquer l'exploitation jusqu'à validation technique")
        checklist.append("Faire une inspection urgente avant utilisation")
        priority = "CRITIQUE"
        reasons.append("niveau de risque IA élevé")
    elif risk.upper() == "MOYEN" and priority != "ELEVEE":
        priority = "MOYENNE"

    if not checklist:
        checklist = [
            "Faire un contrôle visuel général",
            "Vérifier les indicateurs moteur",
            "Confirmer la disponibilité opérationnelle",
            "Valider les équipements de sécurité"
        ]
        reasons.append("aucune anomalie majeure détectée")

    seen = set()
    checklist_unique = []
    for item in checklist:
        if item not in seen:
            checklist_unique.append(item)
            seen.add(item)

    return {
        "message": f"Checklist recommandée pour {data['nom']} (priorité {priority})",
        "priority": priority,
        "reasons": reasons,
        "checklist": checklist_unique
    }


if __name__ == "__main__":
    try:
        if len(sys.argv) != 8:
            print(json.dumps({"error": "Nombre d'arguments invalide"}, ensure_ascii=False))
            sys.exit(1)

        data = {
            "nom": sys.argv[1],
            "temperature": float(sys.argv[2]),
            "pression": float(sys.argv[3]),
            "maintenances": int(float(sys.argv[4])),
            "statut": sys.argv[5],
            "jours": int(float(sys.argv[6])),
            "risk": sys.argv[7]
        }

        result = generate_checklist(data)
        print(json.dumps(result, ensure_ascii=False))

    except Exception as e:
        print(json.dumps({"error": str(e)}, ensure_ascii=False))
        sys.exit(1)