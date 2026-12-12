# RoboCare MedCheck — ยืนยันการกินยาด้วยกล้อง + DEEPCRAFT™ Studio

ระบบตรวจจับว่าผู้ป่วย **กินยาไปแล้วจริง ๆ** ผ่านกล้อง ไม่ใช่แค่เตือนแล้วเดาว่ากิน
แนวทางคือแปลงภาพเป็น **landmark time-series** แล้วเทรนโมเดลเชิงเวลาใน DEEPCRAFT Studio
ซึ่ง export เป็นภาษา C ลงบอร์ด Infineon PSoC ได้ตรง ๆ

## ทำไมไม่เทรน CNN บนภาพตรง ๆ

โมเดลภาพกินแรงเกินกว่าจะรันบน MCU และ "มือแตะปาก" ในภาพนิ่งเฟรมเดียวแยกไม่ออกว่า
กินยา ดื่มน้ำ หรือเช็ดปาก จุดตัดสินอยู่ที่ *ลำดับเวลา* ของท่าทาง เราจึงใช้ MediaPipe
ดึงจุด pose/hand/face แล้วย่อเหลือ **14 ช่องสัญญาณ** ที่ normalize ด้วยความกว้างไหล่
(กล้องใกล้/ไกลได้ผลเท่ากัน) ป้อนเข้า 1D-CNN

ผลที่คอมไพล์แล้ว (ทดสอบกับ `imc.exe` เวอร์ชัน 5.14 บนเครื่องนี้แล้ว):

```
Input  [60, 14] f32     (3 วินาที @ 20 Hz)
Output [4] f32          idle / other_motion / hand_to_mouth / take_pill
RAM    10,752 bytes     Flash  48,560 bytes
```

## 14 ช่องสัญญาณ

| # | ช่อง | ความหมาย |
|---|------|----------|
| 1-2 | `d_rwrist_mouth`, `d_lwrist_mouth` | ระยะข้อมือ–ปาก |
| 3-4 | `d_rindex_mouth`, `d_lindex_mouth` | ระยะปลายนิ้วชี้–ปาก |
| 5-6 | `rwrist_lift`, `lwrist_lift` | ความสูงข้อมือเทียบระดับไหล่ |
| 7-8 | `relbow_angle`, `lelbow_angle` | มุมข้อศอก |
| 9 | `head_pitch` | การเงยหน้า (ท่าตอนกลืน) |
| 10 | `mouth_open` | ระยะห่างริมฝีปาก / ความกว้างหน้า |
| 11 | `min_hand_mouth` | มือที่ใกล้ปากที่สุด |
| 12 | `hand_present` | ตรวจเจอมือหรือไม่ |
| 13-14 | `v_rindex`, `v_lindex` | ความเร็วนิ้วเข้าหาปาก |

## การยืนยันแบบ "เอาให้ชัว"

โมเดลอย่างเดียวยังไม่พอที่จะฟันธงว่ากินยาแล้ว `src/state_machine.py` จึงบังคับให้
เกิดหลักฐานครบตามลำดับ ภายในกรอบเวลาที่กำหนด:

```
PILL_SEEN → AT_MOUTH → AWAIT_SWALLOW → AWAIT_MOUTH_CHECK → CONFIRMED
```

ขั้นสุดท้ายให้ผู้ป่วย **อ้าปากให้กล้องดู** ซึ่งกันเคสอมยาไว้ใต้ลิ้นแล้วคายทิ้ง
เคสที่ระบบเดิมมองไม่เห็น ถ้าขั้นใดขั้นหนึ่งไม่เกิดในเวลา จะจบที่ `FAILED` แล้วให้ทำใหม่
ผลที่ยืนยันได้จะถูกบันทึกลง `data/adherence_log.jsonl` พร้อมหลักฐานแต่ละขั้น

## ลำดับการทำงาน

```powershell
cd D:\TESA\RoboCare_MedCheck
.\.venv\Scripts\python.exe scripts\00_setup_check.py      # เช็คของครบไหม
.\.venv\Scripts\python.exe scripts\01_download_kaggle.py  # โหลดชุดข้อมูล (ต้องมี token)
.\.venv\Scripts\python.exe scripts\03_record_webcam.py --subject s01   # อัดคลิปกินยาเอง
.\.venv\Scripts\python.exe scripts\02_extract_landmarks.py             # วิดีโอ/ภาพ -> time-series
.\.venv\Scripts\python.exe scripts\04_export_deepcraft.py --pad-idle 0.5
.\.venv\Scripts\python.exe scripts\05_train_local.py --epochs 60       # baseline + .h5
.\.venv\Scripts\python.exe scripts\06_compile_imc.py                   # .h5 -> C
.\.venv\Scripts\python.exe scripts\07_realtime_verify.py               # เดโมสด
```

## ชุดข้อมูลจาก Kaggle

กำหนดไว้ใน `config.yaml` ทั้งหมด แก้ได้ตามต้องการ

| ชุด | ใช้ทำอะไร |
|-----|-----------|
| `easonlll/hmdb51` | คลิปวิดีโอ 51 ท่า เอาคลาส drink / eat มาเป็น `hand_to_mouth` และท่าอื่นเป็น `other_motion` / `idle` |
| `meetnagadia/human-action-recognition-har-dataset` | ภาพนิ่ง 15 ท่า ใช้เสริมเฉพาะเฟรมนิ่ง เขียนลง `static.csv` |
| `alexanderyyy/pills-detection-dataset` | ภาพยาแบบ YOLO สำหรับตัวตรวจจับ "มียาอยู่ในมือ" (ขั้น optional) |

**ข้อจำกัดที่ต้องรู้:** ไม่มีชุดข้อมูลสาธารณะไหนที่เป็น "คนกลืนยาเม็ด" จริง ๆ คลาส
`take_pill` ซึ่งเป็นคลาสชี้ขาด จึงต้องอัดเองด้วย `03_record_webcam.py` ข้อมูล Kaggle
ทำหน้าที่เป็นคลาสเปรียบเทียบ (ดื่มน้ำ/กินข้าว/ท่าอื่น) ที่ทำให้โมเดลไม่สับสน
ควรอัดอย่างน้อย 30 คลิปต่อคน จากหลายคน หลายแสงไฟ ทั้งมือซ้ายและขวา

## เอาเข้า DEEPCRAFT Studio

`04_export_deepcraft.py` เขียนออกมาเป็นโครงสร้าง Nested ตามสเปกของ Studio:

```
deepcraft/Data/<label>_<clip>/data.csv     Time + 14 คอลัมน์ฟีเจอร์
deepcraft/Data/<label>_<clip>/data.label   Time,Length,Label,Confidence,Comment
```

จากนั้นใน Studio: `File > New > Project` แล้วเพิ่มโฟลเดอร์ `deepcraft/Data`
เลือก **Nested structure** ตัวโปรเจกต์จะเห็น 4 คลาสและ track ทั้ง 14 ช่องทันที
เทรนใน Studio เพื่อได้ Edge-optimized model + โค้ด C พร้อม ModusToolbox

`05_train_local.py` เป็น baseline ฝั่ง Python ไว้เทียบผลกับที่ Studio เทรนให้
ใช้เลเยอร์เฉพาะที่ Imagimob compiler รองรับ จึง compile ด้วย `imc.exe` ได้เหมือนกัน

## การแบ่งข้อมูล

`05_train_local.py` แบ่ง train/test **ตามตัวบุคคล (subject)** ไม่ใช่ตามหน้าต่างเวลา
เพราะหน้าต่างจากคลิปเดียวกันซ้อนทับกัน ถ้าแบ่งมั่วจะได้ accuracy ปลอม ๆ 99%
แล้วพังตอนเดโมจริง

## โครงสร้างไฟล์

```
config.yaml              ค่าตั้งทั้งหมด: fps, คลาส, การ map ชุดข้อมูล, เกณฑ์ยืนยัน
src/features.py          landmark -> 14 ฟีเจอร์
src/landmarks.py         MediaPipe + ตัวเขียนไฟล์ฟอร์แมต DEEPCRAFT
src/state_machine.py     ตรรกะยืนยันการกินยา
scripts/00..07           ขั้นตอนตามลำดับด้านบน
scripts/dev_check_imc.py ตรวจว่า imc.exe คอมไพล์สถาปัตยกรรมนี้ได้ ก่อนเสียเวลาเทรน
models/                  medcheck.h5, norm.json, c/
```
