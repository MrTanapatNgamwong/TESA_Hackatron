# TESA_Hackatron — RoboCare

โปรเจค TESA IoT Hackathon 2026 ทีม "นิวบี้" — หุ่นยนต์ดูแลผู้สูงอายุที่คอย **ยืนยันการกินยา**
**วัดชีพจร** และ **ตรวจจับใบหน้าคนเพื่อหันกล้อง/ตัวหุ่นยนต์ตาม**

รายละเอียดโจทย์และการออกแบบระบบฉบับเต็มอยู่ใน `TESAIoT2026_นิวบี้_RoboCare.pdf` / `.docx`

## โครงสร้างโฟลเดอร์

```
RoboCare_MedCheck/           โค้ด Python หลัก: landmark -> time-series -> โมเดลยืนยันการกินยา
                              (MediaPipe + state machine PILL_SEEN -> ... -> CONFIRMED)

DEEPCRAFT_Studio/             โปรเจค DEEPCRAFT(TM) Studio (Imagimob) สำหรับเทรน/ทดสอบโมเดล Edge AI
  medication_detection/        ตรวจจับ "Pill" และ "Mouth_Open" จากภาพกล้อง เพื่อใช้เป็นหลักฐานกินยา
  face_tracking/               ตรวจจับ "Human"/ใบหน้า เพื่อหันกล้องหรือตัวหุ่นยนต์ตามคน

firmware/
  telegram_notify/             เฟิร์มแวร์ ESP8266 ส่งแจ้งเตือนผ่าน Telegram Bot
                                (ค่า WiFi/Bot token แยกไว้ใน secrets.h ซึ่งไม่ขึ้น repo
                                 ให้คัดลอกจาก secrets.h.example แล้วกรอกค่าจริงเอง)

PCB_195x150_drawing.pdf, PCB_mounting_holes...pdf   แบบ PCB
ต้นเเบบ.zip                                          โมเดล 3D ต้นแบบตัวเครื่อง (Blender)
รูปแบบการส่งผลงาน_รอบคัดเลือก22ทีม_TESAIoT2026.pdf   เกณฑ์การส่งผลงานของการแข่งขัน
```

## ส่วนประกอบของระบบ

1. **ตรวจจับการกินยา** — `RoboCare_MedCheck` (MediaPipe landmarks + 1D-CNN, export เป็น C ลง Infineon PSoC
   ผ่าน DEEPCRAFT Studio) ยืนยันด้วย state machine ที่บังคับให้อ้าปากให้กล้องเห็นในขั้นสุดท้าย
2. **วัดชีพจร** — เซ็นเซอร์วัดชีพจร (pulse/heart-rate sensor) บนบอร์ด แจ้งเตือนผ่าน Telegram Bot
   เมื่อพบความผิดปกติ (`firmware/telegram_notify`)
3. **ตรวจจับใบหน้าแล้วหันตาม** — โมเดล Object Detection คลาส "Human" เทรนด้วย DEEPCRAFT Studio
   (`DEEPCRAFT_Studio/face_tracking`) ใช้ควบคุมเซอร์โวให้กล้อง/หุ่นยนต์หันตามคน

## หมายเหตุความปลอดภัย

Bot token ของ Telegram ที่เคยฝังอยู่ในโค้ดต้นฉบับถูกถอดออกจาก repo นี้แล้ว — **ควรไป revoke/สร้างใหม่
ผ่าน @BotFather** เพราะเคยถูกบันทึกเป็น plaintext ไว้ก่อนหน้านี้
