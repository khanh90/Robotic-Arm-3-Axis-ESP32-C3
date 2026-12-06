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

### Cấp nguồn (Theo thiết kế gốc)
- Dùng nguồn ngoài **Adapter 5V – tối thiểu 2A–3A** (hoặc 5A nếu dùng MG90S) cấp qua jack DC 5.5×2.1mm.
- **Bắt buộc nối chung GND** giữa nguồn 5V ngoài và chân `GND` của ESP32-C3.
- **Khuyến nghị gắn thêm tụ lọc nguồn:** mắc song song **1 tụ hóa `470µF – 1000µF` (10V hoặc 16V)** (và tùy chọn **1 tụ gốm `100nF`**) giữa `5V` và `GND` gần cụm servo để chống sụt áp (brownout reset) khi 4 servo chạy đồng thời.

---

## Bản in 3D (Dùng bản gốc trên MakerWorld)

Dự án giữ nguyên hoàn toàn phần cơ khí và các file in 3D của tác giả gốc trên MakerWorld:
- **Tải file in 3D:** [Robotic Arm 3-Axis Connected (MakerWorld)](https://makerworld.com/fr/models/1101858-robotic-arm-3-axis-connected)

---

## App Điều Khiển Trên Web (`docs/index.html`)

- **Mở trực tiếp Online:** https://khanh90.github.io/Robotic-Arm-3-Axis-ESP32-C3/
- Hoặc tải file [docs/index.html](docs/index.html) mở trên trình duyệt để kết nối thẳng tới `http://robotic-arm.local` / `http://192.168.4.1` (đã bật sẵn CORS trên firmware ESP32-C3).
- **Tính năng của Web App:**
  - Điều khiển 4 trục trực tiếp (thanh trượt + nút `-5°/+5°` + phím tắt bàn phím `A/D`, `W/S`, `Q/E`, `Z/C`).
  - **Mô phỏng 3D trực quan** theo thời gian thực (chạy được cả khi chưa cắm mạch).
  - **Waypoint Sequencer:** lưu từng tư thế, chạy kịch bản gắp vật 1 lần hoặc lặp liên tục (gửi lệnh gộp `/api/move`).
  - Bật/tắt **Chế độ Nam châm**, chỉnh **Step Delay**, nút **Home (90°)** và **Relax Servos**.

---

## Cấu trúc thư mục

```text
Robotic-Arm-3-Axis-ESP32-C3/
├── RoboticArm_ESP32C3/
│   ├── RoboticArm_ESP32C3.ino   # Chương trình chính (non-blocking + CORS + /api/move)
│   ├── config.h                 # Cấu hình Wi-Fi, chân GPIO, giới hạn góc servo
│   └── web_ui.h                 # Giao diện Web nhúng sẵn trong ESP32-C3 (PROGMEM)
├── docs/
│   └── index.html               # Web Control App (GitHub Pages / mở local)
├── platformio.ini               # Cấu hình build cho PlatformIO
├── img/                         # Ảnh hướng dẫn lắp ráp từ dự án gốc
└── README.md
```

---

## Hướng dẫn nạp code

### Cách 1: Nạp trực tiếp trên trình duyệt (Khuyến nghị — Không cần cài Arduino IDE)
1. Mở **Chrome** hoặc **Edge** trên máy tính và truy cập: https://khanh90.github.io/Robotic-Arm-3-Axis-ESP32-C3/
2. **Rút nguồn Adapter 5V ngoài**, cắm cáp **USB-C** từ máy tính vào mạch ESP32-C3.
3. Chọn đúng loại mạch (**ESP32-C3 SuperMini / XIAO** hoặc **ESP32-C3 DevKitM-1**) và bấm nút **⚡ Nạp Firmware ESP32-C3** → chọn cổng COM → chờ ~15 giây.
4. Nạp xong rút USB-C, cắm nguồn Adapter 5V, kết nối Wi-Fi **`RoboticArm-C3`** (mật khẩu **`12345678`**) và mở **`http://192.168.4.1`**.

> *Nếu muốn cấu hình sẵn Wi-Fi nhà bạn hoặc tùy chỉnh giới hạn góc servo, hãy dùng Cách 2 (Arduino IDE) hoặc Cách 3 (PlatformIO) bên dưới.*

### 1. Cấu hình Wi-Fi (tùy chọn khi tự build)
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
| `GET /api/move?s1=90&s2=90&s3=90&s4=90` | Đặt đồng thời góc cả 4 trục (dùng cho Waypoint Sequencer) |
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
