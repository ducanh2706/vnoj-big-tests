# Bàn giao NOI Singapore cho admin VNOJ

Nov 28, 2026 · @aaron

Nhóm đang đưa 35 bài Finals NOI Singapore 2020–2026 lên VNOJ dưới dạng bài ẩn. 24 bài đã chạy xong qua giao diện web, nhưng còn 9 bài cần quyền admin vì web không làm được. Trang này liệt kê từng bài cần làm gì, kèm sẵn file và init.yml.

## Việc cần admin làm

Bảy bài đầu đã có trang đề trên VNOJ, chỉ thiếu test. Hai bài giao tiếp chưa có trang đề. Mọi bài đều để ẩn, tạo từ tài khoản `bedao`, group OI Style.

| Mã bài | Bài | Trên VNOJ hiện có | Cần admin làm |
| --- | --- | --- | --- |
| `noisg20_final_aesthetic` | Aesthetic | Đề | Đặt tests.zip + init.yml |
| `noisg20_final_progression` | Progression | Đề | Đặt tests.zip + init.yml |
| `noisg22_final_gymbadges` | Gym Badges | Đề | Đặt tests.zip + init.yml |
| `noisg23_final_curtains` | Curtains | Đề | Đặt tests.zip + init.yml |
| `noisg24_final_shops` | Shops | Đề | Đặt tests.zip + init.yml + checker.cpp |
| `noisg25_final_thumper` | Thumper | Đề | Đặt tests.zip + init.yml |
| `noisg26_final_gemstones` | Gemstones | Đề | Đặt tests.zip + init.yml |
| `noisg21_final_archaeologist` | Archaeologist | Chưa có | Tạo đề, host file đính kèm, đặt dữ liệu communication |
| `noisg26_final_lemon` | Lemon | Chưa có | Tạo đề, host file đính kèm, đặt dữ liệu communication |

Hai bài tương tác dạng hàm Toxic Gene (2023) và Toxic Gene 2 (2024) chưa nằm trong đợt này.

## 7 bài test lớn

Trang Test data từ chối mọi lần gửi nặng hơn khoảng 100 MB với lỗi HTTP 413: lần gửi 115 MB bị từ chối, lần gửi 101,5 MB thì qua. Zip của 7 bài này từ 150 đến 349 MB, và nén LZMA vẫn còn trên 120 MB. Vì vậy cần đặt thẳng file vào thư mục dữ liệu của bài trên server.

Mỗi bài có `tests.zip` (file `.in`/`.out` theo tên gốc của NOI) và `init.yml`. Trong init.yml, mỗi subtask là một batch với số điểm bằng phần trăm của subtask, tổng 100. Subtask của NOI dùng chung test, nên một test có thể có mặt trong nhiều batch. 24 bài đã lên cũng cấu hình đúng như vậy.

| Bài | TL | ML | Số test | Batch | tests.zip | Giải nén |
| --- | --- | --- | --- | --- | --- | --- |
| Aesthetic | 2 s | 1024 MB | 98 | 7 | 186 MB | 441 MB |
| Progression | 3 s | 1024 MB | 138 | 6 | 242 MB | 707 MB |
| Gym Badges | 1,5 s | 1024 MB | 100 | 4 | 156 MB | 428 MB |
| Curtains | 1,5 s | 1024 MB | 71 | 6 | 150 MB | 388 MB |
| Shops | 2 s | 1024 MB | 65 | 5 | 274 MB | 630 MB |
| Thumper | 1 s | 1024 MB | 67 | 5 | 210 MB | 453 MB |
| Gemstones | 2 s | 1024 MB | 105 | 9 | 349 MB | 963 MB |

Shops có nhiều đáp án đúng nên dùng checker testlib (`checker.cpp`, chỉ trả AC hoặc WA). Init.yml của Shops đã khai báo checker theo cách trang web tạo cho bài Towers đang chạy: `name: bridged`, `type: testlib`, `lang: CPP20`.

TL và ML trên trang đề đã đặt theo đề gốc. Các bài này chưa chạy thử trên VNOJ. Sau khi đặt test xong, nhóm sẽ nộp lời giải chính thức để kiểm tra. Ở 24 bài đã lên, bước này từng làm lộ một bài cần nâng TL vì máy chấm VNOJ chậm hơn máy của NOI.

## 2 bài giao tiếp: Archaeologist và Lemon

Trong hai bài này, code thí sinh được chạy thành nhiều tiến trình riêng. Một manager chuyển tin giữa các tiến trình đó và chấm điểm. Judge của VNOI chạy được kiểu này qua `dmoj/graders/communication.py`, và bài `tst22_e` là ví dụ đang chạy. Trang Test data không có lựa chọn communication, nên init.yml phải đặt bằng tay.

Manager và stub là bản chuyển từ manager CMS chính thức của NOI sang cách `communication.py` gọi:

- manager nhận các cặp FIFO qua argv và đọc test từ stdin;
- tiến trình thí sinh nhận tin qua stdin/stdout, không có argv;
- kết quả theo quy ước testlib: exit code 0 là AC, 1 là WA, điểm lẻ ghi `points X` ra stderr, với X là điểm tuyệt đối của batch.

Hai bài đã chạy thử trên máy nhóm bằng một harness làm theo `communication.py`, chưa chạy trên VNOJ.

|  | Archaeologist (2021) | Lemon (2026) |
| --- | --- | --- |
| Số tiến trình | 4 | 2 |
| TL / ML theo đề gốc | 12 s / 1024 MB | 5 s / 2048 MB |
| Test | 231 test, 5 batch, zip 0,2 MB | 90 test, 3 batch, zip 57 MB, giải nén 1,7 GB |
| File đặt vào dữ liệu bài | tests.zip, init.yml, manager.cpp, stub.cpp, archaeologist.h | tests.zip, init.yml, manager.cpp, stub.cpp, lemon.h, testlib.h |
| Điểm | Manager chỉ trả AC hoặc WA | Manager in điểm lẻ theo batch, nên điểm batch phải giữ 10 / 30 / 60 |

Một số điểm cần lưu ý:

- `testlib.h` của Lemon là testlib 0.9.46, bản thường mà checker trên VNOJ vẫn dùng, không phải bản sửa của CMS.
- Lemon cho 2048 MB trong đề gốc, nhưng form trên web chỉ nhận tối đa 1024 MB. Admin quyết mức ML.
- Hai bài chỉ nhận C++, vì stub viết bằng C++.

Mỗi bài có `statement.md` (đề tiếng Việt, theo bố cục TST 2025) và `attachments.zip` (header, trình chấm mẫu, input mẫu cho thí sinh). Trong đề, dòng "Tải trình chấm mẫu tại đây" đang trỏ tới `attachments.zip`: cần host file này, ví dụ trên vnoi-admin.github.io như các bài TST 2025, rồi thay link. Đề Archaeologist có 13 hình trong `images/`, cần upload lên VNOJ rồi thay đường dẫn `images/...` trong đề.

## Thư mục đính kèm

Mọi file nằm trong thư mục `noi-vnoj-handover` (khoảng 1,5 GB), chia theo mã bài. Mỗi thư mục con là nội dung cần đặt vào thư mục dữ liệu của bài đó, trừ `statement.md`, `images/` và `attachments.zip` là để tạo trang đề.

```
noi-vnoj-handover/
  tests-lon/
    noisg20_final_aesthetic/     tests.zip  init.yml
    noisg20_final_progression/   tests.zip  init.yml
    noisg22_final_gymbadges/     tests.zip  init.yml
    noisg23_final_curtains/      tests.zip  init.yml
    noisg24_final_shops/         tests.zip  init.yml  checker.cpp
    noisg25_final_thumper/       tests.zip  init.yml
    noisg26_final_gemstones/     tests.zip  init.yml
  giao-tiep/
    noisg21_final_archaeologist/ tests.zip  init.yml  manager.cpp  stub.cpp  archaeologist.h
                                 statement.md  images/  attachments.zip
    noisg26_final_lemon/         tests.zip  init.yml  manager.cpp  stub.cpp  lemon.h  testlib.h
                                 statement.md  attachments.zip
```

Mọi init.yml đã được kiểm tra: đọc được bằng YAML, tổng điểm 100, và mọi file test nhắc tới đều có trong tests.zip.
