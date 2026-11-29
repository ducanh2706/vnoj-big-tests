# Bài cho admin VNOJ: test lớn và bài giao tiếp (COCI, Singapore NOI, JOI)

Repo này có mọi thứ admin cần để hoàn tất 21 bài trên oj.vnoi.info mà tài khoản `bedao` không làm được qua giao diện web. Cả 21 bài **đã có trang đề** trên VNOJ (đang ẩn, đề và thông số đã đặt xong). Admin chỉ cần đưa test và file chấm vào thư mục data của từng bài, và với 4 bài giao tiếp thì thêm một link tải trong đề.

> **`tests.zip` của 17 bài lớn không nằm trong thư mục bài mà ở [Release v1](https://github.com/ducanh2706/vnoj-big-tests/releases/tag/v1)** (GitHub không cho push file trên 100 MB vào repo). Mỗi thư mục bài có file `TESTS.md` với link tải thẳng và mã SHA-256. 4 bài giao tiếp thì `tests.zip` nằm ngay trong thư mục bài.

Có 2 lý do web không làm được:

- **17 bài có `tests.zip` trên 100 MiB.** Upload qua trang Test data bị Cloudflare chặn (HTTP 413). Nén lại bằng LZMA hoặc bzip2 chỉ giảm 15–25%: các bài này vẫn vượt hoặc sát giới hạn (Strange Machine còn 99,7 MiB).
- **4 bài giao tiếp** (Archaeologist, Lemon, Toxic Gene, Toxic Gene 2) dùng grader `communication` của judge-server VNOI (`dmoj/graders/communication.py`). Trang Test data không có lựa chọn này, nên `init.yml` phải đặt bằng tay.

## 1. Tải và kiểm tra file

Zip của 17 bài lớn nằm ở Release `v1` (tên `<code>.tests.zip`). Zip của 4 bài giao tiếp nhỏ (dưới 60 MB) nằm ngay trong thư mục bài trong repo.

```bash
git clone git@github.com:ducanh2706/vnoj-big-tests.git
cd vnoj-big-tests
gh release download v1 -R ducanh2706/vnoj-big-tests -D release
cd release && shasum -a 256 -c SHA256SUMS   # 22 dòng OK (5 file COCI thừa, xem cuối mục 2)
```

Kiểm tra nội dung: mỗi `tests.zip` chỉ chứa file text `.in` / `.out` ở thư mục gốc, không có file chạy được, không có thư mục con. Danh sách file và kích thước: `release/MANIFEST.txt` (17 bài lớn) và `noi/<code>/MANIFEST.txt` (4 bài giao tiếp). File code duy nhất là các `.cpp` / `.h` trong repo, đọc được trực tiếp:

- `checker.cpp` (3 bài): checker testlib.
- `manager.cpp`, `stub.cpp`, `<tên>.h`, `testlib.h` (4 bài giao tiếp): trình chấm communication. `testlib.h` là testlib 0.9.46 bản thường, giống bản checker trên VNOJ đang dùng.

## 2. Đưa test của 17 bài lớn lên VNOJ

Với mỗi bài trong bảng dưới:

1. Lấy `release/<code>.tests.zip`, đổi tên thành `tests.zip`.
2. Lấy `init.yml` (và `checker.cpp` nếu cột "File cần đặt" có) trong thư mục `<nguồn>/<code>/` của repo.
3. Chép các file đó vào thư mục data của bài, tức đường dẫn `<code>/tests.zip`, `<code>/init.yml`, ... trên backend lưu data của bài đó (theo trường `storage` của bài: thư mục `DMOJ_PROBLEM_DATA_ROOT` hoặc S3 khai báo trong `DMOJ_STORAGE_CONFIG_PATH`; xem `judge/utils/problem_data_storage.py`). Đây cũng là chỗ judge đọc data, cạnh thư mục `joi23_ho_maze` chẳng hạn. Tên file phải giữ đúng như trong bảng.
4. **Không bấm Save ở trang `/problem/<code>/test_data` sau khi chép.** Khi Save, site chạy `ProblemDataCompiler` (`judge/utils/problem_data.py`); form của các bài này không có test nào nên site **xóa** `init.yml` vừa đặt. Trang Test data sẽ vẫn hiện trống: bình thường, vì judge chỉ đọc `init.yml` và file trong thư mục data.
5. Mở `/problem/<code>/test_data/init`, kiểm tra nội dung khớp với `init.yml` của repo.

Cách chấm điểm:

- **JOI, NOI**: mỗi subtask là một batch, điểm của batch bằng % của subtask (tổng 100). Một test dùng chung cho nhiều subtask được lặp lại ở mỗi batch. Định dạng giống `init.yml` VNOJ tự sinh cho `joi23_ho_maze`.
- **COCI**: mỗi test 1 điểm, không có batch. Định dạng giống `init.yml` của `coci2223_r1_berilij`.
- Bài có `checker.cpp`: `init.yml` đã khai báo `checker: {name: bridged, args: {files: checker.cpp, lang: CPP20, type: testlib}}`, giống `coci2223_r1_berilij` và `noisg22_final_towers`.

| Code | Tên | TL | ML | Test | Chấm | File cần đặt vào thư mục data | Zip |
|---|---|---|---|---|---|---|---|
| [`coci2324_r3_restorani`](https://oj.vnoi.info/problem/coci2324_r3_restorani) | COCI 2023/2024 - Contest 3 - Restorani | 2s | 512M | 146 test, mỗi test 1 điểm | testlib, file checker.cpp | `coci2324_r3_restorani.tests.zip` → đổi tên `tests.zip`, `init.yml`, `checker.cpp` | [148 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/coci2324_r3_restorani.tests.zip) |
| [`coci2324_r3_slucajnacesta`](https://oj.vnoi.info/problem/coci2324_r3_slucajnacesta) | COCI 2023/2024 - Contest 3 - Slucajna Cesta | 3s | 512M | 109 test, mỗi test 1 điểm | testlib, file checker.cpp | `coci2324_r3_slucajnacesta.tests.zip` → đổi tên `tests.zip`, `init.yml`, `checker.cpp` | [451 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/coci2324_r3_slucajnacesta.tests.zip) |
| [`coci2425_r3_stablo`](https://oj.vnoi.info/problem/coci2425_r3_stablo) | COCI 2024/2025 - Contest 3 - Stablo | 2s | 512M | 68 test, mỗi test 1 điểm | standard | `coci2425_r3_stablo.tests.zip` → đổi tên `tests.zip`, `init.yml` | [221 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/coci2425_r3_stablo.tests.zip) |
| [`coci2425_r5_stabloii`](https://oj.vnoi.info/problem/coci2425_r5_stabloii) | COCI 2024/2025 - Contest 5 - Stablo II | 3.5s | 512M | 101 test, mỗi test 1 điểm | standard | `coci2425_r5_stabloii.tests.zip` → đổi tên `tests.zip`, `init.yml` | [659 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/coci2425_r5_stabloii.tests.zip) |
| [`coci2526_r2_dodatna`](https://oj.vnoi.info/problem/coci2526_r2_dodatna) | COCI 2025/2026 - Contest 2 - Dodatna | 1s | 512M | 104 test, mỗi test 1 điểm | standard | `coci2526_r2_dodatna.tests.zip` → đổi tên `tests.zip`, `init.yml` | [125 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/coci2526_r2_dodatna.tests.zip) |
| [`joi24_ho_giftexchange`](https://oj.vnoi.info/problem/joi24_ho_giftexchange) | JOI 2024 - Final Round - Gift Exchange | 2.5s | 1024M | 111 test; 8 batch, điểm 4/5/10/31/8/12/18/12 | standard | `joi24_ho_giftexchange.tests.zip` → đổi tên `tests.zip`, `init.yml` | [135 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/joi24_ho_giftexchange.tests.zip) |
| [`joi25_ho_miteleferico`](https://oj.vnoi.info/problem/joi25_ho_miteleferico) | JOI 2025 - Final Round - Mi Teleferico | 2s | 1024M | 137 test; 7 batch, điểm 7/8/11/23/9/22/20 | standard | `joi25_ho_miteleferico.tests.zip` → đổi tên `tests.zip`, `init.yml` | [566 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/joi25_ho_miteleferico.tests.zip) |
| [`joi26_sf_jeweler`](https://oj.vnoi.info/problem/joi26_sf_jeweler) | JOI 2026 - Semifinal Stage - Jeweler | 2s | 1024M | 61 test; 5 batch, điểm 12/17/21/23/27 | standard | `joi26_sf_jeweler.tests.zip` → đổi tên `tests.zip`, `init.yml` | [182 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/joi26_sf_jeweler.tests.zip) |
| [`joi26_sf_newbridge`](https://oj.vnoi.info/problem/joi26_sf_newbridge) | JOI 2026 - Semifinal Stage - New Bridge | 2s | 1024M | 100 test; 6 batch, điểm 5/8/9/18/28/32 | standard | `joi26_sf_newbridge.tests.zip` → đổi tên `tests.zip`, `init.yml` | [334 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/joi26_sf_newbridge.tests.zip) |
| [`joi26_sf_strangemachine`](https://oj.vnoi.info/problem/joi26_sf_strangemachine) | JOI 2026 - Semifinal Stage - Strange Machine | 2s | 1024M | 162 test; 7 batch, điểm 6/10/9/8/23/14/30 | standard | `joi26_sf_strangemachine.tests.zip` → đổi tên `tests.zip`, `init.yml` | [138 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/joi26_sf_strangemachine.tests.zip) |
| [`noisg20_final_aesthetic`](https://oj.vnoi.info/problem/noisg20_final_aesthetic) | Singapore NOI 2020 - Finals - Aesthetic | 2s | 1024M | 98 test; 7 batch, điểm 5/8/7/15/16/22/27 | standard | `noisg20_final_aesthetic.tests.zip` → đổi tên `tests.zip`, `init.yml` | [187 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg20_final_aesthetic.tests.zip) |
| [`noisg20_final_progression`](https://oj.vnoi.info/problem/noisg20_final_progression) | Singapore NOI 2020 - Finals - Progression | 3s | 1024M | 138 test; 6 batch, điểm 9/15/35/11/13/17 | standard | `noisg20_final_progression.tests.zip` → đổi tên `tests.zip`, `init.yml` | [242 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg20_final_progression.tests.zip) |
| [`noisg22_final_gymbadges`](https://oj.vnoi.info/problem/noisg22_final_gymbadges) | Singapore NOI 2022 - Finals - Gym Badges | 1.5s | 1024M | 100 test; 4 batch, điểm 15/9/27/49 | standard | `noisg22_final_gymbadges.tests.zip` → đổi tên `tests.zip`, `init.yml` | [156 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg22_final_gymbadges.tests.zip) |
| [`noisg23_final_curtains`](https://oj.vnoi.info/problem/noisg23_final_curtains) | Singapore NOI 2023 - Finals - Curtains | 1.5s | 1024M | 71 test; 6 batch, điểm 3/6/15/20/36/20 | standard | `noisg23_final_curtains.tests.zip` → đổi tên `tests.zip`, `init.yml` | [150 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg23_final_curtains.tests.zip) |
| [`noisg24_final_shops`](https://oj.vnoi.info/problem/noisg24_final_shops) | Singapore NOI 2024 - Finals - Shops | 2s | 1024M | 65 test; 5 batch, điểm 7/13/18/24/38 | testlib, file checker.cpp | `noisg24_final_shops.tests.zip` → đổi tên `tests.zip`, `init.yml`, `checker.cpp` | [274 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg24_final_shops.tests.zip) |
| [`noisg25_final_thumper`](https://oj.vnoi.info/problem/noisg25_final_thumper) | Singapore NOI 2025 - Finals - Thumper | 1s | 1024M | 67 test; 5 batch, điểm 18/21/32/13/16 | standard | `noisg25_final_thumper.tests.zip` → đổi tên `tests.zip`, `init.yml` | [211 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg25_final_thumper.tests.zip) |
| [`noisg26_final_gemstones`](https://oj.vnoi.info/problem/noisg26_final_gemstones) | Singapore NOI 2026 - Finals - Gemstones | 2s | 1024M | 105 test; 9 batch, điểm 2/5/9/4/8/16/18/15/23 | standard | `noisg26_final_gemstones.tests.zip` → đổi tên `tests.zip`, `init.yml` | [350 MB](https://github.com/ducanh2706/vnoj-big-tests/releases/download/v1/noisg26_final_gemstones.tests.zip) |

Release `v1` còn 5 zip COCI không cần dùng nữa (`coci2122_r4_autobus`, `coci2122_r4_parkovi`, `coci2324_r1_an2dl`, `coci2526_r3_domjenak`, `coci2526_r6_skijanje`): 5 bài này đã đủ test trên VNOJ.

## 3. Đưa 4 bài giao tiếp lên VNOJ

Mỗi bài có thư mục `noi/<code>/`. Với mỗi bài:

1. Chép vào thư mục data của bài: `tests.zip`, `init.yml`, `manager.cpp`, `stub.cpp`, file `.h` của bài và `testlib.h` (cột "File cần đặt" ở bảng dưới). Không cần `statement.md`, `info.yml`, `MANIFEST.txt`, `attachments.zip`.
2. Như mục 2: không bấm Save ở trang Test data; kiểm tra `/problem/<code>/test_data/init`.
3. Host file `noi/<code>/attachments.zip` ở một chỗ tải công khai (ví dụ cách các bài TST 2025 để file trên vnoi-admin.github.io). File này là trình chấm mẫu cho thí sinh: header, file mẫu và input mẫu.
4. Vào `/problem/<code>/edit`, ô **Problem body**, tìm dòng `Tải trình chấm mẫu [tại đây](attachments.zip).` và thay `attachments.zip` bằng link vừa host. Bấm Save.

Cách chấm: grader `communication`, kiểu `testlib`. Judge chạy `manager.cpp` với test trên stdin và các FIFO trên argv; mỗi tiến trình thí sinh được biên dịch từ `stub.cpp` + code thí sinh + file `.h` (signature grader). Manager trả kết quả theo quy ước testlib: exit code 0 là AC, 1 là WA, 3 là lỗi trình chấm, 7 là điểm lẻ với dòng `points X` trên stderr, X là **điểm tuyệt đối** của batch. Vì vậy điểm các batch trong `init.yml` phải giữ nguyên. Các bài communication đang có trên VNOJ (`tst22_e`, `tst25_bai3`) cũng chạy theo cách này.

| Code | Tên | TL | ML | Test | Tiến trình | File cần đặt vào thư mục data |
|---|---|---|---|---|---|---|
| [`noisg21_final_archaeologist`](https://oj.vnoi.info/problem/noisg21_final_archaeologist) | Singapore NOI 2021 - Finals - Archaeologist | 12s | 1024M | 231 test; 5 batch, điểm 6/14/15/18/47 | 4 | `tests.zip`, `init.yml`, `archaeologist.h`, `manager.cpp`, `stub.cpp` |
| [`noisg23_final_toxic`](https://oj.vnoi.info/problem/noisg23_final_toxic) | Singapore NOI 2023 - Finals - Toxic Gene | 1s | 1024M | 35 test; 1 batch, điểm 100 | 1 | `tests.zip`, `init.yml`, `manager.cpp`, `stub.cpp`, `testlib.h`, `toxic.h` |
| [`noisg24_final_toxic2`](https://oj.vnoi.info/problem/noisg24_final_toxic2) | Singapore NOI 2024 - Finals - Toxic Gene 2 | 1s | 1024M | 57 test; 2 batch, điểm 10/90 | 1 | `tests.zip`, `init.yml`, `manager.cpp`, `stub.cpp`, `testlib.h`, `toxic.h` |
| [`noisg26_final_lemon`](https://oj.vnoi.info/problem/noisg26_final_lemon) | Singapore NOI 2026 - Finals - Lemon | 10s (đề gốc 5s) | 1024M trên VNOJ (đề gốc 2048M, admin quyết có nâng không) | 90 test; 3 batch, điểm 10/30/60 | 2 | `tests.zip`, `init.yml`, `lemon.h`, `manager.cpp`, `stub.cpp`, `testlib.h` |

Ghi chú từng bài:

- **Lemon**: TL trên VNOJ đặt 10 s (đề gốc 5 s): lời giải chính thức chạy 4,2–4,9 s mỗi test trên máy chấm VNOJ và bị TLE ở 5 s. Đề gốc cho 2048M; trang đề đang đặt 1024M vì form không nhận số lớn hơn. Admin quyết có nâng lên 2048M không.
- **Toxic Gene, Toxic Gene 2**: bài gốc là bài tương tác dạng hàm. Judge VNOI chọn signature grader trước interactive grader nên không ghép header với interactor được; vì vậy chuyển sang communication với 1 tiến trình thí sinh. Logic chấm giữ nguyên interactor đã kiểm tra.
- Toxic Gene: 1 batch 100 điểm, điểm lẻ theo số truy vấn lớn nhất của một lần gọi (công thức trong đề).
- Toxic Gene 2: batch 1 (10 điểm) đúng hết mới có điểm; batch 2 (90 điểm) được `90 × sqrt(21 / q)` khi dùng q > 21 truy vấn.

Đã kiểm tra trên máy bằng một harness chạy giống `communication.py` (mở FIFO đúng thứ tự judge mở). Toxic Gene: lời giải chính thức AC 35/35; lời giải dùng 572 truy vấn được 2,75 điểm; 6 lời giải sai đều WA đúng lý do (trả sai loại, in ra stdout, không trả lời, crash, ký tự lạ, mẫu quá 300); lời giải lặp vô hạn bị dừng. Toxic Gene 2: lời giải chính thức AC 57/57 (21 truy vấn); lời giải dùng 51 truy vấn được 57,75/90 ở batch 2 và AC ở batch 1; 7 lời giải sai đều WA. Archaeologist và Lemon đã được kiểm tra cùng cách khi làm bàn giao NOI (xem `noi/BAN-GIAO-NOI.md`).

## Đã đối chiếu với mã nguồn VNOJ

Mọi `init.yml` trong repo đã được so với code hiện tại của VNOI-Admin/OJ (`judge/utils/problem_data.py`, cách site tự sinh `init.yml`) và VNOI-Admin/judge-server (`dmoj/problem.py`, `dmoj/graders/communication.py`, `dmoj/contrib/testlib.py`), bản trên nhánh master ngày 26/11/2026:

- Bài thường và bài batch: cùng các khóa site tự sinh (`archive`, `test_cases`, `batched`, `points`, `in`, `out`, `checker: {name, args}`).
- Bài giao tiếp: các khóa `communication.manager.files` / `lang`, `type: testlib`, `num_processes`, `signature.entry` / `header` đúng như `communication.py` đọc; test chỉ cần `in`. Manager mở FIFO đúng thứ tự judge mở (`m_to_u` rồi `u_to_m`). Exit code và dòng `points X` đúng như `contrib/testlib.py` đọc (X là điểm tuyệt đối, phải nằm trong [0, điểm batch]).
- Judge chọn signature grader trước interactive grader (`Problem.grader_class`), vì vậy Toxic Gene phải chạy bằng communication.
- File test lớn nhất trong repo là 27,6 MB, dưới giới hạn 256 MB mỗi test của judge (`test_size_limit`).

## Lời giải để nộp thử (4 bài giao tiếp)

Lời giải chính thức của NOI, nộp bằng C++17 hoặc C++20 (code không có `main`; judge tự ghép với `stub.cpp` và file `.h`). Đã nộp trên VNOJ ngày 29/11/2026, cả 4 bài 100/100:

| Bài | File | Kết quả trên VNOJ |
|---|---|---|
| Toxic Gene | [`noi/noisg23_final_toxic/sol/noisg23_final_toxic.cpp`](noi/noisg23_final_toxic/sol/noisg23_final_toxic.cpp) | 100/100, chậm nhất 0,36 s / 1 s |
| Toxic Gene 2 | [`noi/noisg24_final_toxic2/sol/noisg24_final_toxic2.cpp`](noi/noisg24_final_toxic2/sol/noisg24_final_toxic2.cpp) | 100/100, chậm nhất 0,03 s / 1 s |
| Archaeologist | [`noi/noisg21_final_archaeologist/sol/noisg21_final_archaeologist.cpp`](noi/noisg21_final_archaeologist/sol/noisg21_final_archaeologist.cpp) | 100/100 |
| Lemon | [`noi/noisg26_final_lemon/sol/noisg26_final_lemon.cpp`](noi/noisg26_final_lemon/sol/noisg26_final_lemon.cpp) | 100/100, chậm nhất 5,41 s / 10 s |

Lemon: NOI không có lời giải nào đạt cả 3 subtask, nên file này gộp 3 lời giải chính thức theo subtask (`sol_3`, `sol_16_opt`, `sol_17_opt`), mỗi lời giải một namespace.

## 4. Thông số chung đã đặt trên VNOJ

Cả 21 bài: tạo từ tài khoản `bedao`, đang ẩn, điểm 0.01, partial bật, loại bài "Chưa phân loại". Nhóm: COCI = 19 (COCI), NOI = 3 (OI Style), JOI = 9 (Japan OI). TL và ML trong hai bảng trên đúng với trang đề hiện tại. Đề trong `statement.md` trùng nội dung đề trên VNOJ (hình đã upload lên VNOJ); repo giữ bản gốc để đối chiếu, admin không cần đăng lại đề.

## 5. Sau khi xong

Báo lại cho mình. Mình sẽ mở từng bài kiểm tra `/test_data/init` và nộp thử lời giải (bài COCI và NOI dùng lời giải chính thức, trừ Gym Badges vì NOI 2022 không công bố lời giải; JOI không kèm lời giải nên với JOI và Gym Badges chỉ kiểm tra test và batch chạy đúng).

## 6. Nguồn gốc test

Test lấy từ bản lưu trữ chính thức, chỉ đổi tên file và đổi xuống dòng CRLF thành LF, nên checksum khác bản gốc.

- COCI: archive.org, item `oi-ted-coci-archive` (bản lưu trữ của hsin.hr/coci).
- Singapore NOI: GitHub `noisg` (`sg_noi_archive`, `noi_2022_finals`, `noi_2023`, `noi-2024-final`, `noi-2025-finals`, `noi-2026-finals`).
- JOI: www2.ioi-jp.org, file `<năm>-ho-data.zip` (Final Round) và `2026-sf-data.zip` (Semifinal Stage).

`noi/BAN-GIAO-NOI.md` là tài liệu bàn giao NOI cũ (28/11, trước khi có Toxic Gene). README này là bản đầy đủ và mới nhất.
