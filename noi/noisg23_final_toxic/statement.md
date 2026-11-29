Máy bay của thỏ Benson bị vi khuẩn độc xâm chiếm và Benson phải điều tra chúng!

Benson có ~n~ loài vi khuẩn. Mỗi loài thuộc đúng một trong ba loại: vi khuẩn thường (*Regular*), vi khuẩn mạnh (*Strong*) và vi khuẩn độc (*Toxic*). Có ~t~ loài là vi khuẩn độc, và dữ liệu đảm bảo có ít nhất một loài như vậy ~(t \ge 1)~. Lưu ý rằng Benson không biết giá trị của ~t~.

Benson muốn xác định loại của từng loài vi khuẩn. Để phân tích, Benson có thể bỏ vi khuẩn vào một cái máy. Cậu tự chọn loài của từng con, và mỗi loài bỏ vào bao nhiêu con cũng được, kể cả ~0~ con. Các con vi khuẩn bỏ vào máy tạo thành một mẫu thử. Do máy có kích thước giới hạn, tổng số vi khuẩn trong một mẫu thử không được vượt quá ~300~.

Ba loại vi khuẩn có tính chất như sau:

- Vi khuẩn thường sống sót nếu trong mẫu thử không có vi khuẩn độc nào, và chết nếu trong mẫu thử có ít nhất một vi khuẩn độc.
- Vi khuẩn mạnh luôn sống sót.
- Vi khuẩn độc tiết ra chất độc giết chết mọi vi khuẩn trong mẫu thử không phải là vi khuẩn mạnh. Bản thân vi khuẩn độc luôn chết.

Với mỗi mẫu thử, máy cho Benson biết tổng số vi khuẩn còn sống. Mỗi lần dùng máy tốn thời gian, mà Benson lại không có nhiều thời gian, nên cậu chỉ được dùng máy tối đa ~600~ lần. Hãy giúp Benson xác định mỗi loài vi khuẩn là vi khuẩn thường, mạnh hay độc, dùng càng ít mẫu thử càng tốt.

## Chi tiết cài đặt

Đây là bài tương tác. Bài này chỉ cho phép nộp bằng C++. Chương trình của bạn không được đọc từ input chuẩn hay in ra output chuẩn.

Bạn cần khai báo thư viện `#include "toxic.h"` ở đầu chương trình và cài đặt hàm sau:

```cpp
void determine_type(int n)
```

Hàm này được gọi tối đa ~100~ lần trong mỗi test, với ~n~ là số loài vi khuẩn. Loại của các loài vi khuẩn ở mỗi lần gọi có thể khác nhau. Trong mỗi test, chương trình phải xử lý xong mọi lần gọi trong giới hạn thời gian và bộ nhớ.

Để giải bài, bạn được gọi các hàm sau của trình chấm:

```cpp
int query_sample(std::vector<int> species)
void answer_type(int x, char c)
```

Hàm `query_sample` nhận một mảng một chiều `species`, mô tả loài của từng con vi khuẩn trong mẫu thử mà chương trình chọn. Kích thước của `species` không được vượt quá ~300~. Hàm trả về số con vi khuẩn còn sống trong mẫu thử đó. Mảng `species` **không bị thay đổi** sau khi gọi `query_sample`.

Hàm `answer_type` nhận một số nguyên `x` và một ký tự `c`. Chương trình có thể gọi hàm này khi đã chắc chắn loài `x` thuộc loại mà `c` biểu diễn. Ký tự `c` có thể là `'R'`, `'S'` hoặc `'T'`, lần lượt ứng với vi khuẩn thường, mạnh và độc. Chương trình phải gọi hàm này cho mọi loài vi khuẩn.

Bạn sẽ nhận kết quả *Wrong Answer* và chương trình bị dừng ngay lập tức trong các trường hợp sau:

- `query_sample` hoặc `answer_type` được gọi với tham số không hợp lệ.
- `answer_type` xác định sai loại của một loài vi khuẩn.
- `determine_type` kết thúc mà vẫn còn loài vi khuẩn chưa được xác định bằng `answer_type`.
- `query_sample` được gọi quá ~600~ lần trong một lần gọi `determine_type`.

## Ràng buộc

~n = 300~.

~1 \le t \le 30~.

Trình chấm của bài này không mang tính thích ứng. Điều này có nghĩa là đáp án của mỗi test đã được cố định từ trước và không thay đổi trong lúc chương trình của bạn chạy.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~100\%~ | Không có giới hạn gì thêm |

## Cách tính điểm

Điểm của bạn phụ thuộc vào số lần gọi `query_sample` lớn nhất trong một lần gọi `determine_type`, xét trên mọi test. Gọi số đó là ~m~, điểm của bạn được tính như sau:

$$
\text{Điểm} =
\begin{cases}
0 & \text{nếu } m > 600 \\[6pt]
2 + 7 \times \dfrac{600 - m}{260} & \text{nếu } 340 < m \le 600 \\[6pt]
9 + 15 \times \dfrac{340 - m}{65} & \text{nếu } 275 < m \le 340 \\[6pt]
24 + 22 \times \dfrac{275 - m}{85} & \text{nếu } 190 < m \le 275 \\[6pt]
46 + 54 \times \dfrac{190 - m}{40} & \text{nếu } 150 < m \le 190 \\[6pt]
100 & \text{nếu } m \le 150
\end{cases}
$$

## Sample Grader

Tải trình chấm mẫu [tại đây](attachments.zip).

Tệp đính kèm gồm trình chấm mẫu `stub.cpp`, file header `toxic.h`, file mẫu `toxic.cpp` và hai input mẫu: `sample1.txt` ứng với ví dụ ở phần Notes, còn `sample2.txt` có ~tc = 100~ và ~n = 300~.

Trình chấm mẫu đọc input theo định dạng sau. Dòng đầu tiên chứa hai số nguyên ~tc~ và ~n~, trong đó ~tc~ là số lần gọi `determine_type`. ~tc~ dòng tiếp theo, mỗi dòng chứa một xâu gồm ~n~ ký tự thuộc tập `RST`, ký tự thứ ~i~ cho biết loại của loài vi khuẩn ~i~.

Với mỗi lần gọi `determine_type`, trình chấm mẫu in ra một số nguyên trên một dòng. Nếu chương trình rơi vào một trong các trường hợp bị *Wrong Answer*, trình chấm mẫu in ra `-1` và dừng ngay, các lần gọi `determine_type` còn lại sẽ không được thực hiện. Ngược lại, trình chấm mẫu in ra số lần gọi `query_sample`.

## Notes

Giả sử ~n = 5~, loài ~1~ và ~2~ là vi khuẩn độc, loài ~3~ và ~4~ là vi khuẩn thường, còn loài ~5~ là vi khuẩn mạnh. Trường hợp này ứng với xâu `TTRRS`. Hàm của bạn được gọi như sau:

```cpp
determine_type(5)
```

Một cách tương tác có thể như sau:

| Lời gọi | Giá trị trả về |
|---|:-:|
| `query_sample([1,2,3,4,5])` | ~1~ |
| `query_sample([3,3,4,5])` | ~4~ |
| `answer_type(1,'T')` | |
| `answer_type(2,'T')` | |
| `answer_type(3,'R')` | |
| `answer_type(4,'R')` | |
| `answer_type(5,'S')` | |

Lần gọi `query_sample` đầu tiên dùng mỗi loài một con. Chỉ có con vi khuẩn loài ~5~ sống sót nên trình chấm trả về ~1~.

Lần gọi `query_sample` thứ hai dùng hai con loài ~3~, một con loài ~4~ và một con loài ~5~. Trong mẫu thử không có vi khuẩn độc nên cả bốn con đều sống sót và trình chấm trả về ~4~.

Đến đây, chương trình thấy đã đủ thông tin để xác định loại của mọi loài vi khuẩn, nên gọi `answer_type` ~5~ lần như trong bảng. Các lời gọi này không trả về giá trị nào. Chương trình đã xác định đúng loại của cả ~n = 5~ loài và gọi `query_sample` không quá ~600~ lần, nên được tính là đúng ở test này.

Ví dụ này không thỏa mãn giới hạn của bài và chỉ dùng để thử chương trình. Bạn không cần giải đúng ví dụ này để đạt điểm tối đa.
