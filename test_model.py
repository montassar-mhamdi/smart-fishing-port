import joblib
import pandas as pd
from datetime import datetime

model = joblib.load("boat_failure_model.pkl")

today = pd.Timestamp(datetime.now().date())

# --------- CHOISIS TON CAS ICI ---------

date_acquisition = pd.Timestamp("2024-04-10")
date_derniere_maintenance = pd.Timestamp("2026-04-05")

sample = pd.DataFrame([{
    "CAPACITE": 1800,
    "TEMPERATURE_MOTEUR": 69.0,
    "PRESSION_HUILE": 58.0,
    "NIVEAU_CARBURANT": 88.0,
    "CHARGE_ACTUELLE": 28.0,
    "NB_MAINTENANCES": 1,
    "AGE": (today - date_acquisition).days / 365,
    "JOURS_MAINT": (today - date_derniere_maintenance).days
}])

# ---------------------------------------

prediction = model.predict(sample)[0]
probability = model.predict_proba(sample)[0][1]

print("Prediction PANNE :", int(prediction))
print("Probabilite PANNE :", round(float(probability), 4))

if probability >= 0.75:
    print("Niveau de risque : ELEVE")
elif probability >= 0.45:
    print("Niveau de risque : MOYEN")
else:
    print("Niveau de risque : FAIBLE")