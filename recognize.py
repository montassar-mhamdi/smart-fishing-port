#!/usr/bin/env python3
# recognize.py <image_path> <embeddings.json>
# Compares face in image against known embeddings
# Prints: MATCH:id  or  UNKNOWN  or  NO_FACE
import sys
import json
import numpy as np
import face_recognition

THRESHOLD = 0.5   # lower = stricter. 0.5 is a good balance.

if len(sys.argv) < 3:
    print("NO_ARGS")
    sys.exit(1)

image = face_recognition.load_image_file(sys.argv[1])
encodings = face_recognition.face_encodings(image)

if not encodings:
    print("NO_FACE")
    sys.exit(0)

current = encodings[0]

with open(sys.argv[2], 'r') as f:
    records = json.load(f)

if not records:
    print("NO_RECORDS")
    sys.exit(0)

best_id   = None
best_dist = float('inf')

for rec in records:
    known = np.array(rec['embedding'], dtype=np.float64)
    dist  = np.linalg.norm(current - known)
    if dist < best_dist:
        best_dist = dist
        best_id   = rec['id']

if best_id is not None and best_dist < THRESHOLD:
    print(f"MATCH:{best_id}")
else:
    print("UNKNOWN")
