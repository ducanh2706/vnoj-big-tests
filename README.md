# Test lớn cho VNOJ (COCI, Singapore NOI, JOI)

Repo này chứa test của 22 bài mà file `tests.zip` lớn hơn 100 MB. Upload qua web oj.vnoi.info bị Cloudflare chặn (lỗi 413), nên cần admin chép thẳng lên server.

Tài liệu bàn giao riêng cho các bài NOI: [noi/BAN-GIAO-NOI.md](noi/BAN-GIAO-NOI.md).

## Trong repo và trong Release

- `<nguồn>/<code>/init.yml`: cấu hình test của VNOJ cho bài đó.
- `<nguồn>/<code>/checker.cpp`: checker testlib (chỉ 5 bài có). Đây là file code duy nhất, mã nguồn để đọc được.
- Release `v1`: 22 file `<code>.tests.zip`, kèm `SHA256SUMS` và `MANIFEST.txt`.
- Mỗi zip chỉ có file text `.in` / `.out` ở thư mục gốc. Không có file chạy được, không có thư mục con. `MANIFEST.txt` liệt kê tên và kích thước từng file.

## Cách kiểm tra file tải về

```bash
gh release download v1 -R ducanh2706/vnoj-big-tests
shasum -a 256 -c SHA256SUMS
unzip -l <code>.tests.zip
```

## Cách đưa lên VNOJ

1. Đổi tên `<code>.tests.zip` thành `tests.zip`.
2. Chép `tests.zip`, `init.yml` (và `checker.cpp` nếu có) vào thư mục data của bài `<code>` trên server.
3. Mở `/problem/<code>/test_data/init` để xem VNOJ đã đọc đúng cấu hình.

Bài JOI và NOI: mỗi subtask là một batch, điểm bằng % của subtask; test dùng chung cho nhiều subtask được lặp lại ở mỗi batch. Bài COCI: mỗi test 1 điểm, giống các bài COCI đã có trên VNOJ.

Trạng thái trên VNOJ (2026-11-28): bài JOI và NOI đã có trang đề (đang ẩn), chỉ thiếu test. 10 bài COCI chưa có trang đề.

## Danh sách bài

| Nguồn | Code | Tên | TL | ML | Chấm điểm | Checker | tests.zip |
|---|---|---|---|---|---|---|---|
| COCI | `coci2526_r2_dodatna` | COCI 2025/2026 - Contest 2 - Dodatna | 1s | 512M | 104 test × 1 điểm | — | 125 MB |
| COCI | `coci2425_r5_stabloii` | COCI 2024/2025 - Contest 5 - Stablo II | 3.5s | 512M | 101 test × 1 điểm | — | 659 MB |
| COCI | `coci2526_r3_domjenak` | COCI 2025/2026 - Contest 3 - Domjenak | 1s | 512M | 71 test × 1 điểm | có | 104 MB |
| COCI | `coci2122_r4_parkovi` | COCI 2021/2022 - Contest 4 - Parkovi | 3s | 512M | 78 test × 1 điểm | có | 105 MB |
| COCI | `coci2122_r4_autobus` | COCI 2021/2022 - Contest 4 - Autobus | 1s | 512M | 65 test × 1 điểm | — | 117 MB |
| COCI | `coci2526_r6_skijanje` | COCI 2025/2026 - Contest 6 - Skijanje | 1s | 512M | 104 test × 1 điểm | — | 108 MB |
| COCI | `coci2425_r3_stablo` | COCI 2024/2025 - Contest 3 - Stablo | 2s | 512M | 68 test × 1 điểm | — | 221 MB |
| COCI | `coci2324_r3_slucajnacesta` | COCI 2023/2024 - Contest 3 - Slucajna Cesta | 3s | 512M | 109 test × 1 điểm | có | 451 MB |
| COCI | `coci2324_r3_restorani` | COCI 2023/2024 - Contest 3 - Restorani | 2s | 512M | 146 test × 1 điểm | có | 148 MB |
| COCI | `coci2324_r1_an2dl` | COCI 2023/2024 - Contest 1 - AN2DL | 4s | 512M | 24 test × 1 điểm | — | 122 MB |
| NOI | `noisg20_final_aesthetic` | Singapore NOI 2020 - Finals - Aesthetic | 2s | 1024M | 7 batch | — | 187 MB |
| NOI | `noisg20_final_progression` | Singapore NOI 2020 - Finals - Progression | 3s | 1024M | 6 batch | — | 242 MB |
| NOI | `noisg22_final_gymbadges` | Singapore NOI 2022 - Finals - Gym Badges | 1.5s | 1024M | 4 batch | — | 156 MB |
| NOI | `noisg23_final_curtains` | Singapore NOI 2023 - Finals - Curtains | 1.5s | 1024M | 6 batch | — | 151 MB |
| NOI | `noisg24_final_shops` | Singapore NOI 2024 - Finals - Shops | 2s | 1024M | 5 batch | có | 274 MB |
| NOI | `noisg25_final_thumper` | Singapore NOI 2025 - Finals - Thumper | 1s | 1024M | 5 batch | — | 211 MB |
| NOI | `noisg26_final_gemstones` | Singapore NOI 2026 - Finals - Gemstones | 2s | 1024M | 9 batch | — | 350 MB |
| JOI | `joi24_ho_giftexchange` | JOI 2024 - Final Round - Gift Exchange | 2.5s | 1024M | 8 batch | — | 135 MB |
| JOI | `joi26_sf_strangemachine` | JOI 2026 - Semifinal Stage - Strange Machine | 2s | 1024M | 7 batch | — | 138 MB |
| JOI | `joi26_sf_jeweler` | JOI 2026 - Semifinal Stage - Jeweler | 2s | 1024M | 5 batch | — | 182 MB |
| JOI | `joi26_sf_newbridge` | JOI 2026 - Semifinal Stage - New Bridge | 2s | 1024M | 6 batch | — | 333 MB |
| JOI | `joi25_ho_miteleferico` | JOI 2025 - Final Round - Mi Teleferico | 2s | 1024M | 7 batch | — | 566 MB |

ML 2048M của JOI được hạ xuống 1024M (mức tối đa của VNOJ). Không bài nào trong repo cần 2048M.

## Nguồn gốc test

Test lấy từ bản lưu trữ chính thức, chỉ đổi tên file và đổi xuống dòng CRLF thành LF. Nội dung không bị sửa, nên checksum khác bản gốc.

- COCI: archive.org, item `oi-ted-coci-archive` (bản sao lưu trữ của hsin.hr/coci).
- Singapore NOI: GitHub `noisg` (`sg_noi_archive`, `noi_2022_finals`, `noi_2023`, `noi-2024-final`, `noi-2025-finals`, `noi-2026-finals`).
- JOI: www2.ioi-jp.org, file `<năm>-ho-data.zip` (Final Round) và `2026-sf-data.zip` (Semifinal Stage).
