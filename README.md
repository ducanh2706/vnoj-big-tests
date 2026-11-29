# Bài cho admin VNOJ: test lớn và bài giao tiếp (COCI, Singapore NOI, JOI)

Repo này gom mọi thứ admin cần để đưa 19 bài lên oj.vnoi.info mà giao diện web không làm được. 17 bài có `tests.zip` lớn hơn 100 MB nên Cloudflare chặn khi upload (lỗi 413). 2 bài NOI là bài giao tiếp (communication), trang Test data không có lựa chọn này.

Tài liệu bàn giao riêng cho các bài NOI: [noi/BAN-GIAO-NOI.md](noi/BAN-GIAO-NOI.md).

## Mỗi thư mục bài có gì

Thư mục `<nguồn>/<code>/`:

- `info.yml`: thông số để tạo bài trên VNOJ (code, tên, nguồn, nhóm, TL, ML, điểm, partial, checker, trạng thái hiện tại).
- `statement.md`: đề tiếng Việt, đúng nội dung đề đang dùng trên VNOJ.
- `img/` hoặc `images/`: hình trong đề (nếu có). Đề trỏ tới hình bằng đường dẫn tương đối, nên khi tạo bài cần upload hình lên VNOJ rồi thay link.
- `init.yml`: cấu hình test của VNOJ.
- `checker.cpp`: checker testlib (3 bài). Bài giao tiếp có thêm `manager.cpp`, `stub.cpp`, file `.h`, `attachments.zip` (trình chấm mẫu cho thí sinh) và `tests.zip`.

22 file `tests.zip` lớn nằm ở Release `v1` với tên `<code>.tests.zip`, kèm `SHA256SUMS` và `MANIFEST.txt`. 5 file COCI trong đó không cần dùng nữa (autobus, parkovi, an2dl, domjenak, skijanje), vì 5 bài này đã đủ test trên VNOJ. Mỗi zip chỉ có file text `.in` / `.out` ở thư mục gốc, không có file chạy được. File code duy nhất là các `.cpp` / `.h` trong repo, đọc được trực tiếp.

## Kiểm tra file tải về

```bash
gh release download v1 -R ducanh2706/vnoj-big-tests
shasum -a 256 -c SHA256SUMS
unzip -l <code>.tests.zip
```

## Cách đưa lên VNOJ

Mọi bài đều để ẩn, tạo từ tài khoản `bedao`, điểm 0.01, partial bật, loại bài "Chưa phân loại". Nhóm: COCI = 19 (COCI), NOI = 3 (OI Style), JOI = 9 (Japan OI).

Cả 19 bài trong repo đều đã có trang đề trên VNOJ (ẩn), admin chỉ cần đưa test lên.

**17 bài test lớn** (JOI, NOI, COCI):

1. Đổi tên `<code>.tests.zip` thành `tests.zip`.
2. Chép `tests.zip`, `init.yml` (và `checker.cpp` nếu có) vào thư mục data của bài trên server.
3. Mở `/problem/<code>/test_data/init` để xem VNOJ đọc đúng cấu hình.

**2 bài giao tiếp NOI** (Archaeologist, Lemon):

1. Chép mọi file trong thư mục bài (trừ `statement.md`, `info.yml`, `MANIFEST.txt`) vào thư mục data; `init.yml` đã khai báo grader communication. Cách chấm xem ở `noi/BAN-GIAO-NOI.md`.
2. Đề có dòng "Tải trình chấm mẫu tại đây" đang trỏ tới `attachments.zip` (đường dẫn tương đối, chưa tải được). Cần host file `attachments.zip` trong thư mục bài, rồi sửa link trong đề.

`statement.md` và hình vẫn để trong repo làm bản gốc; đề trên VNOJ đã đúng nội dung này.

Chấm điểm: bài JOI và NOI mỗi subtask là một batch, điểm bằng % của subtask; test dùng chung cho nhiều subtask được lặp lại ở mỗi batch. Bài COCI mỗi test 1 điểm, giống các bài COCI đã có trên VNOJ.

## Danh sách bài

### Đã có trang đề, chỉ thiếu test (17 bài)

| Code | Tên | TL | ML | Checker | Hình | Test |
|---|---|---|---|---|---|---|
| [`joi24_ho_giftexchange`](joi/joi24_ho_giftexchange/) | JOI 2024 - Final Round - Gift Exchange | 2.5s | 1024M | — | — | Release v1 |
| [`joi25_ho_miteleferico`](joi/joi25_ho_miteleferico/) | JOI 2025 - Final Round - Mi Teleferico | 2s | 1024M | — | — | Release v1 |
| [`joi26_sf_jeweler`](joi/joi26_sf_jeweler/) | JOI 2026 - Semifinal Stage - Jeweler | 2s | 1024M | — | — | Release v1 |
| [`joi26_sf_newbridge`](joi/joi26_sf_newbridge/) | JOI 2026 - Semifinal Stage - New Bridge | 2s | 1024M | — | — | Release v1 |
| [`joi26_sf_strangemachine`](joi/joi26_sf_strangemachine/) | JOI 2026 - Semifinal Stage - Strange Machine | 2s | 1024M | — | — | Release v1 |
| [`noisg20_final_aesthetic`](noi/noisg20_final_aesthetic/) | Singapore NOI 2020 - Finals - Aesthetic | 2s | 1024M | — | 4 | Release v1 |
| [`noisg20_final_progression`](noi/noisg20_final_progression/) | Singapore NOI 2020 - Finals - Progression | 3s | 1024M | — | — | Release v1 |
| [`noisg22_final_gymbadges`](noi/noisg22_final_gymbadges/) | Singapore NOI 2022 - Finals - Gym Badges | 1.5s | 1024M | — | — | Release v1 |
| [`noisg23_final_curtains`](noi/noisg23_final_curtains/) | Singapore NOI 2023 - Finals - Curtains | 1.5s | 1024M | — | — | Release v1 |
| [`noisg24_final_shops`](noi/noisg24_final_shops/) | Singapore NOI 2024 - Finals - Shops | 2s | 1024M | Có | — | Release v1 |
| [`noisg25_final_thumper`](noi/noisg25_final_thumper/) | Singapore NOI 2025 - Finals - Thumper | 1s | 1024M | — | 1 | Release v1 |
| [`noisg26_final_gemstones`](noi/noisg26_final_gemstones/) | Singapore NOI 2026 - Finals - Gemstones | 2s | 1024M | — | 3 | Release v1 |
| [`coci2324_r3_restorani`](coci/coci2324_r3_restorani/) | COCI 2023/2024 - Contest 3 - Restorani | 2s | 512M | Có | — | Release v1 |
| [`coci2324_r3_slucajnacesta`](coci/coci2324_r3_slucajnacesta/) | COCI 2023/2024 - Contest 3 - Slucajna Cesta | 3s | 512M | Có | — | Release v1 |
| [`coci2425_r3_stablo`](coci/coci2425_r3_stablo/) | COCI 2024/2025 - Contest 3 - Stablo | 2s | 512M | — | — | Release v1 |
| [`coci2425_r5_stabloii`](coci/coci2425_r5_stabloii/) | COCI 2024/2025 - Contest 5 - Stablo II | 3.5s | 512M | — | — | Release v1 |
| [`coci2526_r2_dodatna`](coci/coci2526_r2_dodatna/) | COCI 2025/2026 - Contest 2 - Dodatna | 1s | 512M | — | — | Release v1 |

### Bài giao tiếp NOI, đã có trang đề, chưa có test (2 bài)

| Code | Tên | TL | ML | Checker | Hình | Test |
|---|---|---|---|---|---|---|
| [`noisg21_final_archaeologist`](noi/noisg21_final_archaeologist/) | Singapore NOI 2021 - Finals - Archaeologist | 12s | 1024M | communication | 13 | trong thư mục |
| [`noisg26_final_lemon`](noi/noisg26_final_lemon/) | Singapore NOI 2026 - Finals - Lemon | 5s | 1024M (đề gốc 2048M) | communication | — | trong thư mục |

ML trên VNOJ tối đa 1024M. Lemon cho 2048M trong đề gốc, trang đề đang đặt 1024M; admin quyết có nâng không.

Ngoài repo này, 2 bài NOI Toxic Gene (`noisg23_final_toxic`) và Toxic Gene 2 (`noisg24_final_toxic2`) đã có trang đề nhưng chưa có test và cách chấm: máy chấm VNOI không gộp được kiểu chấm có header với kiểu tương tác, cần chuyển sang kiểu communication. Phần này chưa làm xong.

## Nguồn gốc test

Test lấy từ bản lưu trữ chính thức, chỉ đổi tên file và đổi xuống dòng CRLF thành LF, nên checksum khác bản gốc.

- COCI: archive.org, item `oi-ted-coci-archive` (bản lưu trữ của hsin.hr/coci).
- Singapore NOI: GitHub `noisg` (`sg_noi_archive`, `noi_2022_finals`, `noi_2023`, `noi-2024-final`, `noi-2025-finals`, `noi-2026-finals`).
- JOI: www2.ioi-jp.org, file `<năm>-ho-data.zip` (Final Round) và `2026-sf-data.zip` (Semifinal Stage).
