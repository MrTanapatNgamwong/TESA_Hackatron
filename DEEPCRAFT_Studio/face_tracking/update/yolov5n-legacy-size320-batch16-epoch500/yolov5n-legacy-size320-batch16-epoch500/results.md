# Evaluation Results: yolov5n-legacy-size320-batch16-epoch500

- **Project type:** ObjectDetection
- **Classes:** 3

## Train

| Metric | Value |
| --- | --- |
| Accuracy | 0.9736 |
| F1 Score | 0.9473 |
| mAP@0.5 | 0.9736 |
| mAP@0.5:0.95 | 0.5873 |

### Per-class mAP

| Class | mAP@0.5 | mAP@0.5:0.95 |
| --- | --- | --- |
| Pill | 0.9397 | 0.5932 |
| Mouth_Open | 0.9950 | 0.6017 |
| Hand | 0.9862 | 0.5671 |

### Confusion Matrix

| True \ Pred | (none) | Pill | Mouth_Open | Hand |
| --- | --- | --- | --- | --- |
| (none) | 0 | 3 | 47 | 14 |
| Pill | 35 | 261 | 0 | 0 |
| Mouth_Open | 0 | 0 | 210 | 0 |
| Hand | 3 | 0 | 0 | 214 |

## Validation

| Metric | Value |
| --- | --- |
| Accuracy | 0.9664 |
| F1 Score | 0.9413 |
| mAP@0.5 | 0.9664 |
| mAP@0.5:0.95 | 0.5938 |

### Per-class mAP

| Class | mAP@0.5 | mAP@0.5:0.95 |
| --- | --- | --- |
| Pill | 0.9431 | 0.5996 |
| Mouth_Open | 0.9950 | 0.6549 |
| Hand | 0.9611 | 0.5268 |

### Confusion Matrix

| True \ Pred | (none) | Pill | Mouth_Open | Hand |
| --- | --- | --- | --- | --- |
| (none) | 0 | 0 | 7 | 5 |
| Pill | 5 | 39 | 0 | 0 |
| Mouth_Open | 0 | 0 | 31 | 0 |
| Hand | 1 | 0 | 0 | 31 |

## Test

| Metric | Value |
| --- | --- |
| Accuracy | 0.9677 |
| F1 Score | 0.9381 |
| mAP@0.5 | 0.9677 |
| mAP@0.5:0.95 | 0.5873 |

### Per-class mAP

| Class | mAP@0.5 | mAP@0.5:0.95 |
| --- | --- | --- |
| Pill | 0.9325 | 0.5549 |
| Mouth_Open | 0.9898 | 0.6092 |
| Hand | 0.9809 | 0.5978 |

### Confusion Matrix

| True \ Pred | (none) | Pill | Mouth_Open | Hand |
| --- | --- | --- | --- | --- |
| (none) | 0 | 3 | 13 | 2 |
| Pill | 11 | 74 | 0 | 0 |
| Mouth_Open | 1 | 0 | 59 | 0 |
| Hand | 1 | 0 | 0 | 61 |
