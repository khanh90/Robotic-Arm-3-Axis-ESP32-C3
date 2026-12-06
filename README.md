# Robotic Arm 3-Axis (ESP32-C3 Optimized)

Firmware và giao diện web điều khiển cánh tay robot 3 trục (+ kẹp gắp / nam châm) được tối ưu chuyên biệt cho **ESP32-C3** (ESP32-C3 SuperMini, ESP32-C3 DevKitM-1, Seeed XIAO ESP32C3).

> Dựa trên dự án gốc: [Nitr0sIII/Robotic-Arm-3-Axis-Connected-ESP32-Arduino](https://github.com/Nitr0sIII/Robotic-Arm-3-Axis-Connected-ESP32-Arduino) (Mô hình 3D trên [MakerWorld](https://makerworld.com/fr/models/1101858-robotic-arm-3-axis-connected)).

---

## Điểm tối ưu cho ESP32-C3 so với bản gốc

| Hạng mục | Bản gốc (ESP32) | Bản tối ưu (ESP32-C3) |
| --- | --- | --- |
| **Chân GPIO** | GPIO `13, 12, 15, 4` (**xung đột SPI Flash trên ESP32-C3!**) | GPIO `4, 5, 6, 7` — an toàn, không đụng Flash / Strapping / USB |
| **Điều khiển servo** | `delay()` blocking trong vòng `for` (đơ web server & dễ reset watchdog trên chip 1 nhân) | **Non-blocking `millis()`** — điều khiển đồng thời cả 4 trục mượt mà, không chặn HTTP |
| **Web Server & RAM** | Dùng `WiFiServer` thô, gửi lại toàn bộ HTML 3KB mỗi lần kéo thanh trượt | Dùng `WebServer` + REST JSON API + lưu HTML trong **PROGMEM (Flash)** + debounce 45ms trên trình duyệt |
| **Wi-Fi & Kết nối** | Đứng mãi ở `while (WiFi.status() != WL_CONNECTED)` nếu sai Wi-Fi | Tự động chuyển sang **Access Point (`RoboticArm-C3`)** sau 15s + hỗ trợ **mDNS (`http://robotic-arm.local`)** + tự reconnect |
| **ESP32-C3 SuperMini** | Không xử lý lỗi ăng-ten gốm & USB CDC | Tích hợp sẵn tùy chọn `WiFi.setTxPower(WIFI_POWER_8_5dBm)` và cấu hình USB CDC On Boot |
| **Tính năng thêm** | Chỉ có 4 thanh trượt + khóa nam châm + tốc độ | Thêm nút **Home (90°)**, **Relax Servos** (ngắt PWM chống nóng/rè SG90), giới hạn góc từng trục |
| **Cấu trúc dự án** | Nhúng sẵn thư viện `WiFi` cũ (gây lỗi compile trên C3) | Gọn nhẹ, hỗ trợ cả **Arduino IDE** và **PlatformIO** |

---

## Sơ đồ chân (ESP32-C3 Pinout)

> **Lưu ý quan trọng:** Trên ESP32-C3, **không dùng** GPIO `12–17` (SPI Flash nội), GPIO `2, 8, 9` (Strapping pins), hoặc GPIO `18–19` (USB D−/D+).

| Trục | Servo | ESP32-C3 GPIO |
| --- | --- | --- |
| **Base** (Xoay đế) | Servo 1 | `GPIO 4` |
| **First Joint** (Khớp 1) | Servo 2 | `GPIO 5` |
| **Second Joint** (Khớp 2) | Servo 3 | `GPIO 6` |
| **Claw** (Kẹp gắp) | Servo 4 | `GPIO 7` |
| **Status LED** (Tùy chọn) | LED trên mạch SuperMini | `GPIO 8` (tắt bằng cách đặt `-1` trong `config.h`) |

### Cấp nguồn (Rất quan trọng)
- Dùng nguồn ngoài **Adapter 5V – tối thiểu 2A–3A** (hoặc 5A nếu dùng MG90S) cấp qua jack DC 5.5×2.1mm ở mặt sau đế.
- **Bắt buộc nối chung GND** giữa nguồn 5V ngoài và chân `GND` của ESP32-C3.
- **Khuyến nghị gắn thêm tụ lọc nguồn:** mắc song song **1 tụ hóa `470µF – 1000µF` (10V hoặc 16V)** (và tùy chọn **1 tụ gốm `100nF`**) giữa `5V` và `GND` ngay trong khay kẹp tụ trên nắp đáy để chống sụt áp (brownout reset) khi 4 servo chạy đồng thời.

---

## Bản in 3D tối ưu (`3d_models/`)

Toàn bộ chi tiết cơ khí được thiết kế bằng OpenSCAD tham số ([robotic_arm_esp32c3.scad](3d_models/robotic_arm_esp32c3.scad)) và xuất sẵn **10 file STL** in không cần support (**Support-Free FDM**), kèm hệ thống **đầu gắp đa dụng tháo lắp nhanh (2 ốc M3)**.

> **Tải nhanh tất cả trong 1 file `.3mf`:** [RoboticArm_ESP32C3_AllParts.3mf](3d_models/RoboticArm_ESP32C3_AllParts.3mf) — gom đủ cả 12 chi tiết (đặt sẵn đúng số lượng, tách từng object riêng để mở trực tiếp trong Bambu Studio / OrcaSlicer / PrusaSlicer / Cura).

| File STL | Mô tả & Điểm tối ưu | Số lượng |
| --- | --- | :---: |
| `01_base_housing.stl` | Đế tròn Ø96mm, lỗ **Jack DC 5V**, khe **USB-C** nạp code không cần tháo đế, 8 gờ đỡ mâm xoay | 1 |
| `02_turntable_plate.stl` | Mâm xoay Ø92mm + tháp gắn Servo Khớp 1 gia cố gân + khe luồn dây xuống đế | 1 |
| `03_arm_link1.stl` | Cánh tay dưới 95mm, khoét giảm tải, rãnh đi dây, hốc âm cần servo SG90 | 1 |
| `04_arm_link2.stl` | Cánh tay trên 95mm + giá gắn Servo 4 / đầu đa dụng tháo lắp nhanh | 1 |
| `05_claw_jaw.stl` | **Ngàm kẹp song song có bánh răng** (mặt kẹp phẳng chống trượt + rãnh chữ V kẹp vật tròn & vuông) | 2 |
| `06_magnet_holder.stl` | **Đầu nam châm** Neodymium Ø10×3mm (hút ốc vít / linh kiện kim loại) | 1 |
| `07_base_bottom_cover.stl` | Nắp đáy tích hợp **khay gài ESP32-C3 SuperMini**, **kẹp tụ 470–1000µF**, khe tản nhiệt & **hốc đối trọng Ø34mm** | 1 |
| `08_curved_jaw.stl` | **Ngàm cong ôm vật trụ/cầu** (Ø15–45mm: pin, bút, ống, bóng nhỏ) | 2 |
| `09_pen_holder.stl` | **Đầu kẹp bút / Stylus** (Ø8–12mm có lỗ vít M3 siết chặt — vẽ mini / bấm màn hình) | 1 |
| `10_sensor_cam_mount.stl` | **Giá gắn Cảm biến / ESP32-CAM / Laser** (gắn HC-SR04, camera mini, đèn laser) | 1 |

**Thông số cắt lớp (Slicer) khuyến nghị:** PLA/PETG, chiều cao lớp `0.2mm`, infill `20%` (Gyroid/Grid), `3` wall loops, **không cần support**.

---

## Demo 3D tương tác trên Web

Mở file [docs/index.html](docs/index.html) trực tiếp trên trình duyệt (hoặc bật GitHub Pages cho thư mục `/docs`) để:
- Điều khiển thử cả 4 trục non-blocking theo thời gian thực + chạy chế độ **Demo Gắp tự động**.
- Chuyển chế độ **X-Ray Đế** để xem vị trí lắp đặt ESP32-C3, Jack DC 5V và tụ lọc bên trong.
- Chuyển chế độ **Tách chi tiết in 3D (Exploded View)** để kiểm tra cấu trúc lắp ráp.

---

## Cấu trúc thư mục

```text
Robotic-Arm-3-Axis-ESP32-C3/
├── RoboticArm_ESP32C3/
│   ├── RoboticArm_ESP32C3.ino   # Chương trình chính
│   ├── config.h                 # Cấu hình Wi-Fi, chân GPIO, giới hạn góc servo
│   └── web_ui.h                 # Giao diện Web (lưu trong PROGMEM)
├── 3d_models/
│   ├── robotic_arm_esp32c3.scad # File nguồn CAD tham số (OpenSCAD)
│   └── stl/                     # 7 file STL sẵn sàng in 3D
├── docs/
│   └── index.html               # Web Demo 3D tương tác
├── platformio.ini               # Cấu hình build cho PlatformIO
├── img/                         # Ảnh hướng dẫn lắp ráp từ dự án gốc
└── README.md
```

---

## Hướng dẫn nạp code

### 1. Cấu hình Wi-Fi (tùy chọn)
Mở [RoboticArm_ESP32C3/config.h](RoboticArm_ESP32C3/config.h) và sửa:
```cpp
#define WIFI_SSID     "TEN_WIFI_CUA_BAN"
#define WIFI_PASSWORD "MAT_KHAU_WIFI"
```
> Nếu để nguyên `"YOUR_WIFI_SSID"` (hoặc không kết nối được Wi-Fi sau 15 giây), ESP32-C3 sẽ tự phát Wi-Fi **Access Point**:
> - **SSID:** `RoboticArm-C3`
> - **Password:** `12345678`
> - **Địa chỉ truy cập:** `http://192.168.4.1`

### 2. Nạp bằng Arduino IDE
1. Cài đặt **esp32** board package (phiên bản 2.x hoặc 3.x) trong *Boards Manager*.
2. Cài thư viện **ESP32Servo** (tác giả Kevin Harrington / John K. Bennett) trong *Library Manager*.
3. Mở file `RoboticArm_ESP32C3/RoboticArm_ESP32C3.ino`.
4. Chọn board: **ESP32C3 Dev Module** (hoặc **XIAO_ESP32C3**).
5. **Bật Serial cho ESP32-C3 SuperMini:** vào `Tools` → `USB CDC On Boot` → chọn **Enabled**.
6. Nhấn **Upload**.

### 3. Nạp bằng PlatformIO
```bash
# Cho ESP32-C3 SuperMini (mặc định)
pio run -e esp32-c3-supermini -t upload

# Cho ESP32-C3 DevKitM-1
pio run -e esp32-c3-devkitm-1 -t upload

# Cho Seeed XIAO ESP32C3
pio run -e seeed_xiao_esp32c3 -t upload
```

---

## Truy cập giao diện điều khiển
- Khi kết nối Wi-Fi thành công, mở trình duyệt và truy cập:
  - **`http://robotic-arm.local`** (qua mDNS), hoặc
  - Địa chỉ IP in ra trên Serial Monitor (`115200 baud`).
- Khi ở chế độ AP, kết nối Wi-Fi `RoboticArm-C3` và mở **`http://192.168.4.1`**.

---

## REST API

Firmware cung cấp JSON API gọn nhẹ (đồng thời giữ tương thích ngược với URL bản gốc như `/servo1=90`):

| Endpoint | Mô tả |
| --- | --- |
| `GET /` | Giao diện web điều khiển |
| `GET /api/state` | Lấy trạng thái hiện tại (góc, tốc độ, nam châm, RSSI, RAM trống) |
| `GET /api/servo?id=1&angle=90` | Đặt góc mục tiêu cho servo `id` (`1`–`4`), góc `0`–`180` |
| `GET /api/magnets?state=on\|off` | Bật/tắt chế độ nam châm (khóa servo 4 - kẹp gắp) |
| `GET /api/speed?delay=10` | Chỉnh độ trễ mỗi bước góc (`1`–`50` ms) |
| `GET /api/home` | Đưa toàn bộ cánh tay về vị trí gốc (`90°`) |
| `GET /api/detach` | Ngắt tín hiệu PWM các servo (thả lỏng, tránh nóng/rè) |

---

## Hướng dẫn lắp ráp (tham khảo từ bản gốc)

| Bước 1: Lắp servo đế | Bước 2: Gắn servo lên đĩa xoay |
| :---: | :---: |
| <img src="img/Step1.png" width="260" alt="Step 1"/> | <img src="img/Step2.png" width="260" alt="Step 2"/> |

| Bước 3: Lắp cánh tay thứ 2 | Bước 4: Nối 2 cánh tay vào đế |
| :---: | :---: |
| <img src="img/Step3.png" width="260" alt="Step 3"/> | <img src="img/Step4.png" width="260" alt="Step 4"/> |

| Bước 5: Đấu dây & nạp code | Bước 6: Điều khiển qua Web |
| :---: | :---: |
| <img src="img/Step5.png" width="260" alt="Step 5"/> | <img src="img/Step6.png" width="260" alt="Step 6"/> |

---

## Credits
- Original project & assembly photos: [Nitr0sIII/Robotic-Arm-3-Axis-Connected-ESP32-Arduino](https://github.com/Nitr0sIII/Robotic-Arm-3-Axis-Connected-ESP32-Arduino)
- ESP32-C3 port & firmware optimization: [khanh90/Robotic-Arm-3-Axis-ESP32-C3](https://github.com/khanh90/Robotic-Arm-3-Axis-ESP32-C3)
