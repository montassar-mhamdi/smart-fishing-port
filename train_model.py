import pandas as pd
import joblib
from sklearn.model_selection import train_test_split
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix


def prepare_features(df: pd.DataFrame) -> pd.DataFrame:
    df = df.copy()

    required_columns = [
        "CAPACITE",
        "TEMPERATURE_MOTEUR",
        "PRESSION_HUILE",
        "NB_MAINTENANCES",
        "DATEACQUISITION",
        "DATE_DERNIERE_MAINTENANCE",
        "PANNE",
    ]

    missing = [col for col in required_columns if col not in df.columns]
    if missing:
        raise ValueError(f"Colonnes manquantes dans le dataset : {missing}")

    df["DATEACQUISITION"] = pd.to_datetime(df["DATEACQUISITION"], errors="coerce")
    df["DATE_DERNIERE_MAINTENANCE"] = pd.to_datetime(df["DATE_DERNIERE_MAINTENANCE"], errors="coerce")

    today = pd.Timestamp.today().normalize()

    df["AGE"] = ((today - df["DATEACQUISITION"]).dt.days / 365.25).fillna(0)
    df["JOURS_MAINT"] = (today - df["DATE_DERNIERE_MAINTENANCE"]).dt.days.fillna(999)

    df["CAPACITE"] = pd.to_numeric(df["CAPACITE"], errors="coerce").fillna(0)
    df["TEMPERATURE_MOTEUR"] = pd.to_numeric(df["TEMPERATURE_MOTEUR"], errors="coerce").fillna(0)
    df["PRESSION_HUILE"] = pd.to_numeric(df["PRESSION_HUILE"], errors="coerce").fillna(0)
    df["NB_MAINTENANCES"] = pd.to_numeric(df["NB_MAINTENANCES"], errors="coerce").fillna(0)
    df["PANNE"] = pd.to_numeric(df["PANNE"], errors="coerce").fillna(0).astype(int)

    return df


def train_model():
    df = pd.read_csv("bateaux_dataset.csv")
    df = prepare_features(df)

    features = [
        "CAPACITE",
        "TEMPERATURE_MOTEUR",
        "PRESSION_HUILE",
        "NB_MAINTENANCES",
        "AGE",
        "JOURS_MAINT",
    ]

    X = df[features]
    y = df["PANNE"]

    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.2, random_state=42, stratify=y
    )

    model = RandomForestClassifier(
        n_estimators=200,
        max_depth=8,
        min_samples_split=4,
        min_samples_leaf=2,
        random_state=42
    )

    model.fit(X_train, y_train)
    y_pred = model.predict(X_test)

    print("Accuracy :", round(accuracy_score(y_test, y_pred), 4))
    print("\nClassification report :")
    print(classification_report(y_test, y_pred))
    print("\nConfusion matrix :")
    print(confusion_matrix(y_test, y_pred))

    joblib.dump(model, "boat_failure_model.pkl")
    print("\nModèle sauvegardé : boat_failure_model.pkl")


if __name__ == "__main__":
    train_model()