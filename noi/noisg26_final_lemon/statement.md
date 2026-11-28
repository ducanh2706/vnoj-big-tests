Takina và Chisato đi dự một lễ hội trái cây. Sau một ngày chụp ảnh cùng những cosplayer trái cây mà hai người yêu thích, họ bắt gặp một gian trò chơi.

Luật chơi như sau:

- Có ~n~ quả, mỗi quả được gắn một nhãn khác nhau từ ~1~ đến ~n~.
- Đúng một quả trong số đó là quả chanh, nhưng cả Takina lẫn Chisato đều chưa biết đó là quả nào.
- Takina sẽ lần lượt nhận cả ~n~ quả. Nhiệm vụ của cô là cho Chisato biết nhãn của quả chanh (Chisato bị bịt mắt trong suốt quá trình này).

Trước khi nhận quả nào, Takina được cho một mảng ~p~ là thứ tự nhãn của các quả sẽ được đưa ra: ~p_1~ là nhãn của quả thứ nhất, ~p_2~ là nhãn của quả thứ hai, và cứ thế. Sau đó, Takina viết ra một xâu nhị phân ~b~ dài không quá ~5000~ ký tự (có thể rỗng). Gọi ~x~ là độ dài của ~b~.

Tiếp theo, Takina lần lượt nhận các quả theo thứ tự trên. Mỗi khi nhận một quả, Takina được cho biết quả đó có phải quả chanh hay không.

- Nếu quả đó **không phải** quả chanh, Takina được chọn ăn hoặc không ăn nó. Quyết định này phải đưa ra trước khi nhận quả tiếp theo và không được thay đổi.
- Nếu quả đó **là** quả chanh, Takina không được ăn nó.

Gọi ~y~ là tổng số quả Takina đã ăn.

Cuối cùng, Chisato nhận được xâu ~b~ và **danh sách đã sắp xếp** gồm nhãn của các quả chưa bị ăn. Từ các thông tin này, Chisato phải xác định nhãn của quả chanh.

Takina và Chisato quyết định chơi trò này ~t~ lần. Hãy thiết kế một chiến lược để hai người xác định đúng quả chanh, đồng thời giữ cả ~x~ và ~y~ nhỏ nhất có thể.

## Chi tiết cài đặt

Đây là bài giao tiếp. Bài này chỉ cho phép nộp bằng C++. Chương trình của bạn không được đọc từ input chuẩn hay in ra output chuẩn.

Chương trình của bạn cần có dòng `#include "lemon.h"` ở đầu và cài đặt **ba** hàm.

Với Takina, bạn cần cài đặt:

```cpp
std::string init(int subtask, int n, std::vector<int> p)
```

- `subtask`: số thứ tự của subtask chứa test hiện tại.
- `n`: số quả.
- `p`: mảng có độ dài ~n + 1~, trong đó ~p_0 = 0~, còn ~p_i~ là nhãn của quả thứ ~i~ được đưa cho Takina.
- Hàm này được gọi ~t~ lần trong mỗi test, một lần vào đầu mỗi lượt chơi.

Hàm cần trả về xâu ~b~ có độ dài từ ~0~ đến ~5000~, chỉ gồm các ký tự `0` và `1`. Nếu xâu trả về có độ dài hoặc định dạng không hợp lệ, bạn sẽ nhận kết quả `Wrong Answer`.

```cpp
bool receive_fruit(int id, bool is_lemon)
```

- `id`: nhãn của quả được đưa cho Takina.
- `is_lemon`: `true` nếu quả đó là quả chanh, ngược lại là `false`.
- Trong mỗi lượt của ~t~ lượt chơi, hàm này được gọi ~n~ lần, mỗi quả một lần.

Hàm cần trả về `true` nếu Takina ăn quả đó, ngược lại trả về `false`. Nếu hàm trả về `true` khi `is_lemon` là `true`, bạn sẽ nhận kết quả `Wrong Answer`.

Với Chisato, bạn cần cài đặt:

```cpp
int answer(int subtask, int n, std::string b, std::vector<int> uneaten)
```

- `subtask`: số thứ tự của subtask chứa test hiện tại.
- `n`: số quả.
- `b`: xâu mà `init` đã trả về.
- `uneaten`: vector đã sắp xếp, có độ dài ~n - y + 1~, gồm nhãn của các quả mà Takina không ăn, trong đó ~\mathit{uneaten}_0 = 0~ và ~\mathit{uneaten}_i~ là nhãn nhỏ thứ ~i~ trong số các quả không bị ăn.
- Hàm này được gọi ~t~ lần trong mỗi test, một lần vào cuối mỗi lượt chơi.

Hàm cần trả về một số nguyên là nhãn của quả chanh. Nếu giá trị trả về khác nhãn đúng, bạn sẽ nhận kết quả `Wrong Answer`.

Khi chấm, chương trình gọi các hàm trên được chạy **hai lần**:

1. Ở lần chạy thứ nhất, các bước sau được thực hiện ~t~ lần:
   - `init` được gọi một lần.
   - `receive_fruit` được gọi ~n~ lần, theo thứ tự các quả được đưa cho Takina.
   - Chương trình của bạn có thể lưu và giữ thông tin qua các lần gọi liên tiếp.
2. Ở lần chạy thứ hai, **thứ tự các lượt chơi có thể khác với lần chạy thứ nhất**. Với mỗi lượt trong ~t~ lượt chơi:
   - `answer` được gọi một lần. Ngoài các tham số truyền vào `answer`, chương trình của bạn không được lấy thông tin nào từ lần chạy thứ nhất.

**Vì mỗi hàm có thể được gọi nhiều lần, bạn cần chú ý rằng dữ liệu còn lại từ lần gọi trước có thể ảnh hưởng đến lần gọi hiện tại.**

## Ràng buộc

~1 \le t \le 10^4~.

~n = 500~.

~1 \le p_i \le n~.

Có đúng một quả chanh.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~10\%~ | Không có giới hạn gì thêm |
| ~2~ | ~30\%~ | Không có giới hạn gì thêm |
| ~3~ | ~60\%~ | Không có giới hạn gì thêm |

Ba subtask chỉ khác nhau ở cách tính điểm.

## Cách tính điểm

Mỗi subtask có một cách tính điểm riêng, dựa trên độ dài ~x~ của xâu Takina viết ra và số quả ~y~ mà cô ăn. Điểm của mỗi test được tính theo giá trị lớn nhất của ~x~ và giá trị lớn nhất của ~y~ trong cả ~t~ lượt chơi.

- Subtask ~1~: nếu ~y > 2~, bạn được ~0~ điểm. Ngược lại, bạn được ~10 \times \min(288 / x, 1)~ điểm.
- Subtask ~2~: nếu ~y > 9~, bạn được ~0~ điểm. Ngược lại, bạn được ~30 \times \min(30 / x, 1)~ điểm.
- Subtask ~3~: bạn được ~60 \times \min(20 / (x + y), 1)~ điểm.

Điểm của mỗi subtask là điểm thấp nhất trong các test của subtask đó.

## Sample Grader

Tải trình chấm mẫu [tại đây](attachments.zip).

Tệp đính kèm gồm trình chấm mẫu `grader.cpp`, tệp header `lemon.h`, khung lời giải `lemon.cpp` và hai input mẫu `sample1.txt`, `sample2.txt`.

Trình chấm mẫu (`grader.cpp`) giúp bạn kiểm tra lời giải trên máy. Khác với trình chấm chính thức, trình chấm mẫu chỉ chạy chương trình của bạn **một lần** và không đổi thứ tự các lượt chơi giữa Takina và Chisato.

Input của trình chấm mẫu có dạng như sau. Dòng đầu tiên chứa số nguyên `subtask`. Dòng thứ hai chứa số nguyên ~t~. Tiếp theo là mô tả của ~t~ lượt chơi, mỗi lượt gồm:

- một dòng chứa hai số nguyên ~n~ và ~l~: số quả và nhãn của quả chanh;
- một dòng chứa ~n~ số nguyên ~p_1, p_2, \ldots, p_n~.

Trình chấm mẫu in ra một số thực là tỉ lệ điểm, được tính từ các giá trị ~x~ và ~y~ của mọi lượt chơi.

Trình chấm mẫu có thể in thêm thông báo gỡ lỗi ra standard error. Trình chấm mẫu **không** mô phỏng cách chấm của trình chấm chính thức.

## Notes

Xét một lượt chơi (~t = 1~) với ~n = 4~. Lưu ý rằng ví dụ này không thỏa mãn ràng buộc của input và chỉ dùng để minh họa.

Giả sử Takina được cho thứ tự các quả là ~p = [0, 3, 1, 4, 2]~, tức là các quả được đưa ra theo thứ tự nhãn ~3, 1, 4, 2~, và quả có nhãn ~4~ là quả chanh.

Đầu tiên, `init` được gọi. Takina nhận các tham số `subtask`, ~n~ và ~p~, rồi trả về xâu ~b~.

Sau đó, `receive_fruit` được gọi một lần cho mỗi quả theo thứ tự trên. Mỗi lần như vậy, Takina được cho biết quả đó có phải quả chanh hay không và quyết định có ăn nó hay không.

Cuối cùng, Chisato nhận xâu ~b~ cùng tập nhãn đã sắp xếp của các quả chưa bị ăn, và hàm `answer` được gọi.

Dưới đây là một dãy lời gọi hàm và giá trị trả về có thể xảy ra.

| Bước | Hàm được gọi | Tham số | Giá trị trả về |
|:-:|:-:|:-:|:-:|
| ~1~ | `init` | `(subtask, 4, [0, 3, 1, 4, 2])` | `"101"` |
| ~2~ | `receive_fruit` | `(3, false)` | `true` |
| ~3~ | `receive_fruit` | `(1, false)` | `false` |
| ~4~ | `receive_fruit` | `(4, true)` | `false` |
| ~5~ | `receive_fruit` | `(2, false)` | `true` |
| ~6~ | `answer` | `(subtask, 4, "101", [0, 1, 4])` | `4` |

Trong ví dụ này, Takina ăn các quả có nhãn ~3~ và ~2~, nên các quả chưa bị ăn là ~\{1, 4\}~. Do đó vector `uneaten` truyền vào `answer` là ~[0, 1, 4]~.

Dựa vào ~b~ và `uneaten`, hàm `answer` trả về ~4~, đúng là nhãn của quả chanh. Chiến lược này xác định đúng quả chanh với ~x = 3~ và ~y = 2~.
