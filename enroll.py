#!/usr/bin/env python3
# enroll.py <image_path>
# Detects a face, computes 128-number embedding, prints to stdout as CSV
import sys
import face_recognition

if len(sys.argv) < 2:
    print("NO_IMAGE")
    sys.exit(1)

image = face_recognition.load_image_file(sys.argv[1])
encodings = face_recognition.face_encodings(image)

if not encodings:
    print("NO_FACE")
    sys.exit(1)

# Print 128 numbers separated by commas — Qt reads this
print(','.join(f'{v:.8f}' for v in encodings[0]))
