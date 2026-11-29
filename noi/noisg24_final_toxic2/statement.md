Sau nhiều năm nghiên cứu vi khuẩn độc rất thành công, thỏ Benson đã nghỉ hưu. Người ngoài hành tinh James tiếp quản phòng thí nghiệm của Benson và vừa phát hiện ra một chủng vi khuẩn mới mà anh muốn nghiên cứu.

James có ~n~ loài vi khuẩn, được đánh số từ ~0~ đến ~n - 1~. Mỗi loài thuộc đúng một trong hai loại: vi khuẩn thường (*Regular*) hoặc vi khuẩn độc (*Toxic*). Có ~t~ loài là vi khuẩn độc, và dữ liệu đảm bảo có ít nhất một loài vi khuẩn độc và một loài vi khuẩn thường, tức là ~1 \le t < n~. Lưu ý rằng James không biết giá trị của ~t~.

James muốn xác định loại của từng loài vi khuẩn. Để phân tích, anh mua một cái máy mới thay cho cái máy cũ của Benson. Máy mới cho phép James xếp tối đa ~1000~ mẫu vi khuẩn thành một hàng. Mỗi mẫu chỉ gồm một loài, và nhiều mẫu có thể cùng một loài.

Sau khi James xếp xong các mẫu, máy chạy một số lượt. Trong mỗi lượt, mọi mẫu vi khuẩn thường đứng cạnh một mẫu vi khuẩn độc sẽ chết. Sau đó máy dồn các mẫu còn sống lại để lấp chỗ trống, sao cho chúng lại xếp thành một hàng liền.

Máy dừng lại khi lượt tiếp theo không làm thay đổi số mẫu còn sống so với lượt hiện tại. Như vậy máy luôn chạy ít nhất ~1~ lượt, kể cả khi lượt đầu tiên không có mẫu nào chết.

Sau đó máy báo cho James số mẫu còn sống sau từng lượt. Toàn bộ quá trình này là một lần truy vấn. Mỗi lần dùng máy tốn thời gian, mà James lại không có nhiều thời gian, nên anh chỉ được dùng máy tối đa ~1000~ lần. Hãy giúp James xác định mỗi loài vi khuẩn là vi khuẩn thường hay vi khuẩn độc, dùng càng ít truy vấn càng tốt.

## Chi tiết cài đặt

Đây là bài tương tác. Bài này chỉ cho phép nộp bằng C++. Chương trình của bạn không được đọc từ input chuẩn hay in ra output chuẩn.

Bạn cần khai báo thư viện `#include "toxic.h"` ở đầu chương trình và cài đặt hàm sau:

```cpp
void determine_type(int n)
```

Hàm này được gọi đúng một lần trong mỗi test, với tham số ~n~ là số loài vi khuẩn của James.

Để giải bài, bạn được gọi các hàm sau của trình chấm:

```cpp
std::vector<int> query_machine(std::vector<int> samples)
void answer_type(std::vector<char> v)
```

Hàm `query_machine` nhận mảng `samples` gồm loài của các mẫu vi khuẩn, theo đúng thứ tự bạn xếp chúng vào máy. Kích thước của `samples` không được vượt quá ~1000~, và các phần tử của nó phải là số nguyên từ ~0~ đến ~n - 1~. Sau khi gọi `query_machine`, vector `samples` **không bị thay đổi**.

Hàm `query_machine` trả về một vector gồm số mẫu vi khuẩn còn sống sau từng lượt, cho đến khi máy dừng.

Hàm `answer_type` phải được gọi với một vector `v` gồm đúng ~n~ ký tự, trong đó ~v_i~ là loại của loài ~i~. Mỗi ký tự là `'R'` hoặc `'T'`, lần lượt ứng với vi khuẩn thường và vi khuẩn độc.

Bạn sẽ nhận kết quả *Wrong Answer* và chương trình bị dừng ngay lập tức trong các trường hợp sau:

- `query_machine` được gọi quá ~1000~ lần, hoặc được gọi với quá ~1000~ mẫu.
- `answer_type` được gọi nhiều hơn một lần.
- Vector truyền vào `answer_type` không có đúng ~n~ phần tử, hoặc có loại vi khuẩn bị sai.
- `query_machine` được gọi sau khi đã gọi `answer_type`.
- `determine_type` kết thúc mà `answer_type` vẫn chưa được gọi.

## Ràng buộc

~n = 1000~.

~1 \le t < 1000~.

Trình chấm của bài này không mang tính thích ứng. Điều này có nghĩa là đáp án của mỗi test đã được cố định từ trước và không thay đổi trong lúc chương trình của bạn chạy.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~10\%~ | Loài ~0~ là vi khuẩn độc |
| ~2~ | ~90\%~ | Không có giới hạn gì thêm |

## Cách tính điểm

Subtask ~2~ được chấm điểm một phần, dựa trên số lần truy vấn bạn dùng. Gọi ~q~ là số lần truy vấn lớn nhất trong một test của subtask này. Điểm của bạn được tính như sau:

$$
\text{Điểm} =
\begin{cases}
0 & \text{nếu } q > 1000 \\
90 \times \sqrt{\dfrac{21}{q}} & \text{nếu } 21 < q \le 1000 \\
90 & \text{nếu } q \le 21
\end{cases}
$$

## Sample Grader

Tải trình chấm mẫu [tại đây](attachments.zip).

Tệp đính kèm gồm trình chấm mẫu `stub.cpp`, file header `toxic.h`, file mẫu `toxic.cpp` và hai input mẫu: `sample1.txt` ứng với ví dụ ở phần Notes, còn `sample2.txt` có ~n = 1000~.

Trình chấm mẫu đọc input theo định dạng sau. Dòng đầu tiên chứa số nguyên ~n~ là số loài vi khuẩn. Dòng tiếp theo chứa một xâu gồm ~n~ ký tự `R` hoặc `T`, lần lượt cho biết loại của từng loài vi khuẩn.

Trình chấm mẫu in kết quả của lời gọi `determine_type` trên một dòng. Nếu chương trình rơi vào một trong các trường hợp bị *Wrong Answer*, trình chấm mẫu in ra thông báo *Wrong Answer* tương ứng và dừng ngay. Ngược lại, trình chấm mẫu in ra số lần gọi `query_machine`. Khác với trình chấm thật, trình chấm mẫu không dừng ngay khi `query_machine` được gọi quá ~1000~ lần.

## Notes

**Riêng ở ví dụ này**, ~n = 3~. Ở mọi test khác, ~n = 1000~. Chương trình của bạn không cần giải đúng ví dụ này để được tính là đúng.

Giả sử loài ~0~ là vi khuẩn độc, còn loài ~1~ và ~2~ là vi khuẩn thường. Hàm của bạn được gọi như sau:

```cpp
determine_type(3)
```

Một cách tương tác có thể như sau:

| Lời gọi | Giá trị trả về |
|---|:-:|
| `query_machine([1, 0, 2, 1])` | `[2, 1]` |
| `query_machine([1, 0, 1, 0, 0])` | `[3]` |
| `query_machine([2, 1])` | `[2]` |
| `answer_type(['T', 'R', 'R'])` | |

Lần gọi `query_machine` đầu tiên ứng với việc xếp một mẫu loài ~0~, một mẫu loài ~2~ và hai mẫu loài ~1~ theo thứ tự `[1, 0, 2, 1]`.

Ở lượt thứ nhất, mẫu đầu tiên (loài ~1~) và mẫu thứ ba (loài ~2~) chết vì chúng là vi khuẩn thường và đứng cạnh mẫu loài ~0~ là vi khuẩn độc. Sau lượt này còn ~2~ mẫu sống sót là `[0, 1]`.

Ở lượt thứ hai, mẫu thứ hai (loài ~1~) chết. Sau lượt này còn ~1~ mẫu sống sót là `[0]`. Từ đây, mọi lượt sau cũng chỉ còn ~1~ mẫu sống sót, nên máy dừng và trả về số mẫu còn sống sau từng lượt là `[2, 1]`.

Ở lần gọi `query_machine` thứ hai, trong lượt thứ nhất, mẫu thứ nhất và mẫu thứ ba (đều là loài ~1~) chết. Sau lượt này còn ~3~ mẫu sống sót là `[0, 0, 0]`. Từ đây, mọi lượt sau cũng còn ~3~ mẫu sống sót, nên máy dừng và trả về `[3]`.

Ở lần gọi `query_machine` thứ ba, trong lượt thứ nhất không có mẫu nào chết. Từ đây, mọi lượt sau cũng còn ~2~ mẫu sống sót, nên máy dừng và trả về `[2]`.

Đến đây, chương trình thấy đã đủ thông tin để xác định loại của các loài vi khuẩn, nên gọi `answer_type(['T', 'R', 'R'])`. Lời gọi này không trả về giá trị nào. Chương trình đã xác định đúng loại của cả ~n = 3~ loài, dùng không quá ~1000~ lần truy vấn và không có lời gọi nào không hợp lệ, nên được tính là đúng ở test này.
