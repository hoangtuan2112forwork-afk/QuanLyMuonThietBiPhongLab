# Test case - Quản lý mượn thiết bị phòng lab

## 1. Chuẩn bị

Chạy các lệnh từ thư mục gốc của project (nơi có `main.cpp`), trong PowerShell.

**Nạp dữ liệu mẫu** (ghi đè dữ liệu đang có trong `data`):

```powershell
Copy-Item data\mau\thietbi.txt, data\mau\muontra.txt data -Force
```

Quy ước:

- Mỗi test case bắt đầu từ dữ liệu mẫu mới. Khi thoát chọn **0 (không lưu)** thì lần sau không cần nạp lại, trừ các case mục 6.
- Cột "Nhập" ghi lần lượt từng dòng cần gõ, tính từ menu chính, ngăn cách bằng dấu `/`.
- "Hôm nay" trong dữ liệu mẫu là **31/12/2026**.

## 2. Dữ liệu mẫu

| Mã | Tên | Giá trị | Tình trạng | Số lần mượn | Dùng để thử |
|---|---|---|---|---|---|
| BM01 | Arduino Uno R3 | 250000 | Sẵn sàng | 2 | Từng được mượn, không xóa được |
| BM02 | ESP32 DevKit | 180000 | Đang mượn (P2) | 1 | Quá hạn 4 ngày |
| BM03 | Raspberry Pi 4 | 1500000 | Sẵn sàng | 0 | Mượn mới, xóa được |
| BM04 | STM32 Blue Pill | 120000 | Bảo trì | 0 | Không mượn được |
| CB01 | DHT22 | 85000 | Đang mượn (P3) | 1 | Cảm biến, còn hạn |
| CB02 | HC-SR04 | 30000 | Sẵn sàng | 1 | Từng hư nặng |
| CB03 | MPU6050 | 65000 | Sẵn sàng | 0 | |
| MD01 | Dao động ký Rigol | 8500000 | Sẵn sàng | 4 | Lần mượn thứ 5 phải bảo trì |
| MD02 | Đồng hồ vạn năng | 650000 | Đang mượn (P4) | 1 | Hạn 01/01/2027 |
| MD03 | Máy phát xung | 3200000 | Sẵn sàng | 0 | |

| Mã SV | Họ tên | Đang mượn | Phiếu |
|---|---|---|---|
| 26610001 | Nguyễn Văn An | 3/3 (đủ mức) | P2, P3, P4 chưa trả |
| 26610002 | Trần Thị Bình | 0/3 | P1, P7 đã trả |
| 26610003 | Lê Hoàng Cường | 0/3 | P5, P6 đã trả |
| 26610004 | Phạm Minh Dũng | 0/3 | Chưa mượn lần nào |

Quy tắc của từng loại (tính đa hình):

| Loại | Tiền cọc | Mượn tối đa | Phí trễ/ngày | Hư nhẹ (1) | Hư nặng (2) | Bảo trì sau khi trả |
|---|---|---|---|---|---|---|
| Bo mạch | 30% giá trị | 7 ngày | 10000 | 30% giá trị | 100% giá trị | Hư nhẹ trở lên |
| Cảm biến | Giá trị, tối đa 50000 | 14 ngày | 5000 | 20% giá trị | 100% giá trị | Chỉ khi hư nặng |
| Máy đo | 50% giá trị | 3 ngày | 20000 | Phí hiệu chuẩn | 100% giá trị | Hư nhẹ trở lên, hoặc cứ 5 lần mượn |

## 3. Quản lý thiết bị

| Mã | Mục đích | Nhập | Kết quả mong đợi | Đạt |
|---|---|---|---|---|
| TB01 | Thêm bo mạch | 1 / 1 / 1 / BM05 / Arduino Nano / 150000 / ATmega328 / 22 | "Thành công." Tìm BM05 (mục 3) thấy, tình trạng Sẵn sàng | |
| TB02 | Thêm cảm biến | 1 / 1 / 2 / CB04 / LM35 / 20000 / Nhiệt độ / 1 | "Thành công." | |
| TB03 | Thêm máy đo | 1 / 1 / 3 / MD04 / Máy đo LCR / 2000000 / 0-100kHz / 200000 | "Thành công." | |
| TB04 | Trùng mã | 1 / 1 / 1 / BM01 / Trung / 100000 / x / 5 | "Mã này đã có trong kho." | |
| TB05 | Giá trị âm | 1 / 1 / 1 / BM06 / Test / -1000 / x / 5 | Không tạo được, báo giá trị phải lớn hơn 0 | |
| TB06 | Giá không phải số, số chân IO bằng 0 | 1 / 1 / 1 / BM06 / Test / abc / 100000 / ESP / 0 | Sau `abc`: hỏi lại. Cuối cùng: "Số chân IO phải lớn hơn 0" | |
| TB07 | Mã chứa dấu `;` | 1 / 1 / 1 / BM;6 / Test / 100000 / ESP / 5 | "Mã và tên không được chứa dấu ;" | |
| TB08 | Loại không tồn tại | 1 / 1 / 9 | "Không có loại này." | |
| TB09 | Xóa thiết bị chưa từng mượn | 1 / 2 / BM03 | "Thành công." Tìm BM03 không còn | |
| TB10 | Xóa thiết bị không được phép | 1 / 2 / BM02, lặp lại với BM01, BM04, ZZ | Cả 4 lần đều "Không xóa được" (đang mượn, từng mượn, bảo trì, không có) | |
| TB11 | Gửi và hoàn tất bảo trì | 1 / 4 / BM03 / 5 / BM03 | Hai lần "Thành công.": BM03 thành Bảo trì rồi về Sẵn sàng | |
| TB12 | Bảo trì sai tình trạng | 1 / 4 / BM02 / 5 / BM01 | "Không gửi được", rồi "Không cập nhật được" | |
| TB13 | Tìm theo tên | 1 / 7 / rduino / 7 / zzz | Thấy BM01, rồi "Không tìm thấy thiết bị nào." | |
| TB14 | Lọc tình trạng | 1 / 8 / 1 / 8 / 2 / 8 / 3 / 8 / 5 | 6 sẵn sàng; 3 đang mượn (BM02, CB01, MD02); 1 bảo trì (BM04); "Không có tình trạng này." | |
| TB15 | Lọc khoảng giá | 1 / 9 / 50000 / 200000 / 9 / 200000 / 50000 | BM02, BM04, CB01, CB03; sau đó báo "Khoảng giá sai" | |
| TB16 | Sắp xếp giá tăng | 1 / 10 / 1 | CB02, CB03, CB01, BM04, BM02, BM01, MD02, BM03, MD03, MD01 | |
| TB17 | Sắp xếp giá giảm | 1 / 10 / 2 | Ngược lại với TB16 | |
| TB18 | Sắp xếp số lần mượn | 1 / 11 | MD01, BM01, BM02, CB01, CB02, MD02, BM03, BM04, CB03, MD03 | |

## 4. Quản lý mượn trả

| Mã | Mục đích | Nhập | Kết quả mong đợi | Đạt |
|---|---|---|---|---|
| MT01 | Thêm sinh viên | 2 / 1 / 26610005 / Võ Thị Em / CNTT02 / 2 | "Thành công." Danh sách có 5 người, người mới 0/3 | |
| MT02 | Sinh viên trùng mã | 2 / 1 / 26610001 / A / B | "Mã sinh viên này đã có." | |
| MT03 | Mã sinh viên sai | 2 / 1 / 2661 / A / B, lặp lại với 2661000a | "Mã sinh viên phải có đúng 8 chữ số" cả hai lần | |
| MT04 | Họ tên trống | 2 / 1 / 26610006 / (Enter) / B | "Họ tên không được để trống" | |
| MT05 | Lập phiếu | 2 / 3 / 26610004 / BM03 / 31/12/2026 / 7 | Phiếu P8, hạn 07/01/2027, cọc 450000đ. BM03 thành Đang mượn, sinh viên 1/3 | |
| MT06 | Mượn quá 3 món | 2 / 3 / 26610001 / BM03 / 31/12/2026 / 3 | "Sinh viên đã mượn đủ số thiết bị tối đa" | |
| MT07 | Thiết bị không sẵn sàng | 2 / 3 / 26610004 / BM02 / 31/12/2026 / 3, lặp lại với BM04 | "Thiết bị đang được mượn hoặc đang bảo trì" cả hai lần | |
| MT08 | Quá số ngày theo loại | 2 / 3 / 26610004 / BM03 / 31/12/2026 / 8, lặp lại CB03 với 15 ngày, MD03 với 4 ngày và 0 ngày | "Số ngày mượn không hợp lệ" cả 4 lần | |
| MT09 | Mã không tồn tại | 2 / 3 / 99999999 / BM03 / 31/12/2026 / 3, lặp lại 26610004 với ZZ | "Không có sinh viên mang mã này", "Không có thiết bị mang mã này" | |
| MT10 | Ngày không tồn tại | 2 / 3 / 26610004 / BM03 / 30/02/2027 / 31/12/2026 / 3 | "Ngày không hợp lệ. Mời nhập lại." rồi lập được P8 | |
| MT11 | Trả đúng hạn | 2 / 4 / P4 / 01/01/2027 / 0 | Phí 0đ, hoàn 325000đ. MD02 về Sẵn sàng | |
| MT12 | Trả trễ 4 ngày | 2 / 4 / P2 / 31/12/2026 / 0 | Phí 40000đ, hoàn 14000đ | |
| MT13 | Bo mạch trễ và hư nhẹ | 2 / 4 / P2 / 31/12/2026 / 1 | Phí 94000đ, hoàn 0đ, thu thêm 40000đ. BM02 thành **Bảo trì** | |
| MT14 | Cảm biến hư nhẹ | 2 / 4 / P3 / 31/12/2026 / 1 | Phí 17000đ, hoàn 33000đ. CB01 về **Sẵn sàng** (khác bo mạch) | |
| MT15 | Cảm biến hư nặng | 2 / 4 / P3 / 31/12/2026 / 2 | Phí 85000đ, thu thêm 35000đ. CB01 thành Bảo trì | |
| MT16 | Máy đo trễ và hư nặng | 2 / 4 / P4 / 03/01/2027 / 2 | Phí 690000đ, thu thêm 365000đ | |
| MT17 | Máy đo mượn lần thứ 5 | 2 / 3 / 26610004 / MD01 / 31/12/2026 / 3 / 4 / P8 / 02/01/2027 / 0 | Phí 0đ, hoàn 4250000đ nhưng MD01 vẫn thành **Bảo trì** | |
| MT18 | Phiếu đã trả hoặc không có | 2 / 4 / P1 / 4 / P99 | "Phiếu này đã trả rồi.", "Không có phiếu mang mã này." | |
| MT19 | Dữ liệu trả sai | 2 / 4 / P2 / 19/12/2026 / 0 / 4 / P2 / 31/12/2026 / 3 | "Không nhận trả được" cả hai lần, P2 vẫn chưa trả | |
| MT20 | Lịch sử | 2 / 6 / 26610002 / 7 / MD01 / 6 / 26610004 | P1 và P7; P5; "Không có phiếu nào." | |
| MT21 | Quá hạn | 2 / 8 / 27/12/2026 / 8 / 31/12/2026 / 8 / 02/01/2027 | Không có; P2; P2 và P4 (đúng ngày hạn thì chưa quá hạn) | |
| MT22 | Trả rồi mượn tiếp được | 2 / 4 / P2 / 31/12/2026 / 0 / 3 / 26610001 / BM03 / 31/12/2026 / 3 | Lập được P8, sinh viên 26610001 lại là 3/3 | |

## 5. Báo cáo và menu chính

| Mã | Mục đích | Nhập | Kết quả mong đợi | Đạt |
|---|---|---|---|---|
| BC01 | Báo cáo trên dữ liệu mẫu | 3 | Tổng 10 (4 bo mạch, 3 cảm biến, 3 máy đo); 6 sẵn sàng, 3 đang mượn, 1 bảo trì; cọc đang giữ 429000; phí đã thu 665000; mượn nhiều nhất MD01 (4 lượt) | |
| BC02 | Báo cáo sau khi trả P2 | 2 / 4 / P2 / 31/12/2026 / 0 / 0 / 3 | 7 sẵn sàng, 2 đang mượn; cọc 375000; phí 705000 | |
| MN01 | Nhập sai ở menu | abc / 9 | "Phải nhập một số nguyên", "Không có lựa chọn này." Chương trình không dừng | |

## 6. Lưu và đọc file

Nạp lại dữ liệu mẫu trước mỗi case.

| Mã | Mục đích | Các bước | Kết quả mong đợi | Đạt |
|---|---|---|---|---|
| LF01 | Lưu rồi mở lại | Làm MT05, thoát và chọn 1 (lưu). Mở lại, nhập 2 / 4 / P8 / 05/01/2027 / 0 | Khi mở lại đọc được 8 phiếu. Trả P8: phí 0đ, hoàn 450000đ | |
| LF02 | Thoát không lưu | Xóa BM03 (TB09), thoát chọn 0. Mở lại, tìm BM03 | BM03 vẫn còn | |
| LF03 | File có dòng lỗi | Chạy lệnh A bên dưới rồi mở chương trình, nhập 1 / 6 | "Đã đọc 2 thiết bị", "Bỏ qua 6 dòng lỗi". Chỉ có BM01 và CB03 | |
| LF04 | Không có file | Chạy lệnh B bên dưới rồi mở chương trình, nhập 1 / 6 | Báo chưa đọc được cả hai file, "Kho chưa có thiết bị nào." | |

Lệnh A:

```powershell
Remove-Item data\muontra.txt; Copy-Item data\mau\thietbi_loi.txt data\thietbi.txt -Force
```

Lệnh B:

```powershell
Remove-Item data\thietbi.txt, data\muontra.txt
```
