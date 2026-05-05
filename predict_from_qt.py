import sys
import json
import os
import joblib
import pandas as pd

sys.stdout.reconfigure(encoding="utf-8")
sys.stderr.reconfigure(encoding="utf-8")

def main():
    try:
        if len(sys.argv) != 7:
            print(json.dumps({"error": "Nombre d'arguments invalide"}, ensure_ascii=False), flush=True)
            return 1

        script_dir = os.path.dirname(os.path.abspath(__file__))
        model_path = os.path.join(script_dir, "boat_failure_model.pkl")

        if not os.path.exists(model_path):
            print(json.dumps({"error": "Modèle introuvable: " + model_path}, ensure_ascii=False), flush=True)
            return 1

        capacite = float(sys.argv[1])
        temperature_moteur = float(sys.argv[2])
        pression_huile = float(sys.argv[3])
        nb_maintenances = int(float(sys.argv[4]))
        age = float(sys.argv[5])
        jours_maint = float(sys.argv[6])

        model = joblib.load(model_path)

        sample = pd.DataFrame([{
            "CAPACITE": capacite,
            "TEMPERATURE_MOTEUR": temperature_moteur,
            "PRESSION_HUILE": pression_huile,
            "NB_MAINTENANCES": nb_maintenances,
            "AGE": age,
            "JOURS_MAINT": jours_maint
        }])

        prediction = int(model.predict(sample)[0])
        probability = float(model.predict_proba(sample)[0][1])

        if probability >= 0.75:
            risk_level = "ELEVE"
        elif probability >= 0.45:
            risk_level = "MOYEN"
        else:
            risk_level = "FAIBLE"

        print(json.dumps({
            "prediction": prediction,
            "probability": round(probability, 4),
            "risk_level": risk_level
        }, ensure_ascii=False), flush=True)

        return 0

    except Exception as e:
        print(json.dumps({"error": str(e)}, ensure_ascii=False), flush=True)
        return 1

if __name__ == "__main__":
    sys.exit(main())