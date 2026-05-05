#!/usr/bin/env python3
# recognize_arduino.py <image_path> [id1:emb1 id2:emb2 ...]
# Compares face in image against embeddings passed as CLI args.
# Prints: MATCH:<id>  |  UNKNOWN  |  NO_FACE  |  NO_RECORDS

import sys
import numpy as np
import face_recognition

THRESHOLD = 0.5

if len(sys.argv) < 2:
    print("NO_ARGS")
    sys.exit(1)

# --- Load and encode the image ---
image = face_recognition.load_image_file(sys.argv[1])
encodings = face_recognition.face_encodings(image)

if not encodings:
    print("NO_FACE")
    sys.exit(0)

current = encodings[0]

# --- Parse embeddings from CLI args (argv[2] onwards) ---
records = []
for arg in sys.argv[2:]:
    try:
        parts = arg.split(':', 1)        # split ONLY on first colon
        fish_id = int(parts[0])
        emb = np.fromstring(parts[1], dtype=np.float64, sep=',')
        if emb.shape[0] != 128:
            continue                     # skip malformed embeddings
        records.append((fish_id, emb))
    except Exception:
        continue                         # skip anything that fails silently

if not records:
    print("NO_RECORDS")
    sys.exit(0)

# --- Euclidean distance (same logic as recognize.py) ---
best_id   = None
best_dist = float('inf')

for fish_id, known in records:
    dist = np.linalg.norm(current - known)
    if dist < best_dist:
        best_dist = dist
        best_id   = fish_id

if best_id is not None and best_dist < THRESHOLD:
    print(f"MATCH:{best_id}")
else:
    print("UNKNOWN")
