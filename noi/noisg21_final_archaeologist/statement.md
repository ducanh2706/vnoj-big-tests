Một nhóm nhà khảo cổ đang khám phá một khu di tích. Nhiều người trong nhóm đến muộn, nên những người đến sớm sẽ vào di tích trước khi những người còn lại tới nơi.

Mỗi người trong ~K~ nhà khảo cổ đều có bản đồ của khu di tích. Theo bản đồ, di tích có ~N~ căn phòng được đánh số từ ~0~ đến ~N - 1~, và một số cặp phòng được nối trực tiếp với nhau bằng hành lang hai chiều. Các hành lang không tạo thành chu trình, và từ lối vào có thể đi đến mọi phòng. Lối vào nối trực tiếp với phòng ~0~.

Các nhà khảo cổ không có thời gian để quay lại (tức là không được đi ngược lại một hành lang mà họ đã đi qua), cũng không có thời gian để xem đã có bao nhiêu người vào di tích trước mình. Tuy vậy, trước khi đi qua một hành lang sang phòng tiếp theo, họ có thể đổi độ sáng của căn phòng đang đứng thành một mức bất kì từ ~0~ đến ~L~. Trước khi nhà khảo cổ đầu tiên đến, mọi phòng đều có độ sáng ~0~, và độ sáng của một phòng giữ nguyên cho đến khi có người đổi nó. Khi đang ở trong một phòng, nhà khảo cổ không biết mỗi hành lang dẫn tới phòng nào (trừ hành lang mà họ vừa đi vào và không được đi lại), nhưng biết mình đang ở phòng nào và nhìn thấy độ sáng của căn phòng ở cuối mỗi hành lang.

Có thể coi mỗi nhà khảo cổ đều đã đến căn phòng cuối cùng mà họ muốn ghé trước khi người tiếp theo bước vào di tích.

Hãy giúp các nhà khảo cổ nghĩ ra một chiến lược để khám phá được tất cả các phòng trong di tích!

## Chi tiết cài đặt

Đây là bài giao tiếp. Bạn cần cài đặt chiến lược mà mỗi nhà khảo cổ làm theo để cả nhóm cùng khám phá hết các phòng. Nhớ rằng mỗi nhà khảo cổ không biết đã có bao nhiêu người vào di tích trước mình.

Bạn cần khai báo thư viện `#include "archaeologist.h"` ở đầu chương trình và cài đặt hàm sau:

```cpp
void archaeologist(int N, int K, int L, std::vector<int> map,
                   int lightlevel, std::vector<int> paths);
```

- ~N~: số phòng trong di tích.
- ~K~: số nhà khảo cổ.
- ~L~: độ sáng lớn nhất.
- `map`: mảng gồm ~N~ phần tử, trong đó ~\mathit{map}_0 = -1~ và với mọi ~i \ge 1~, phòng ~i~ được nối trực tiếp với phòng ~\mathit{map}_i~.
- `lightlevel`: độ sáng hiện tại của phòng ~0~.
- `paths`: mảng chứa độ sáng của căn phòng ở cuối mỗi hành lang của phòng ~0~ (trừ hành lang mà nhà khảo cổ đi vào phòng ~0~). Mảng này bị xáo trộn tùy ý trước khi được đưa cho bạn.

Mỗi lần gọi hàm `archaeologist` là hành trình của một nhà khảo cổ, và mọi nhà khảo cổ đều xuất phát từ phòng ~0~. Hàm `archaeologist` sẽ được gọi lần lượt đúng ~K~ lần.

Bên trong hàm `archaeologist`, bạn có thể gọi hai hàm sau, đã được cài đặt sẵn trong trình chấm:

```cpp
void set_light(int level);
```

- Hàm này đặt độ sáng của phòng hiện tại.
- `level`: độ sáng mới, phải nằm trong đoạn từ ~0~ đến ~L~.

```cpp
std::pair<int, std::vector<int>> take_path(int corridor);
```

- Hàm này cho nhà khảo cổ đi qua một hành lang sang phòng kề.
- `corridor`: chỉ số của hành lang cần đi.
- Hàm trả về hai giá trị. Giá trị thứ nhất là số hiệu của phòng mới mà nhà khảo cổ đến. Giá trị thứ hai là mảng chứa độ sáng của căn phòng ở cuối mỗi hành lang của phòng mới này (trừ hành lang mà nhà khảo cổ vừa đi vào). Giống như `paths`, mảng này cũng bị xáo trộn tùy ý trước khi được đưa cho bạn.

Chỉ số hành lang truyền vào `take_path` là chỉ số trong mảng `paths` của hàm `archaeologist` (nếu đang ở phòng ~0~), hoặc trong mảng được trả về ở lần gọi `take_path` ngay trước đó (nếu đang ở một phòng khác phòng ~0~).

Giới hạn thời gian đủ để mỗi nhà khảo cổ gọi `set_light` một lần ở mỗi phòng mà họ đi qua.

Lưu ý: các lần gọi hàm `archaeologist` có thể chạy trên các tiến trình khác nhau, nhưng không đảm bảo mỗi lần gọi chạy trên một tiến trình riêng. Bạn không được dựa vào dữ liệu có thể đã bị các lần gọi `archaeologist` trước thay đổi, chẳng hạn biến toàn cục. Ngoài ra, bạn không được kết thúc tiến trình sớm, ví dụ bằng cách gọi `exit()`.

## Ràng buộc

~1 \le N \le 1000~.

~K~ bằng số phòng cụt, tức là những phòng không có hành lang nào ngoài hành lang mà nhà khảo cổ đi vào phòng đó.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~6\%~ | ~L = 1~, ~\mathit{map}_i = 0~ với mọi ~i \ge 1~ |
| ~2~ | ~14\%~ | ~L = N~ |
| ~3~ | ~15\%~ | ~L~ bằng số hành lang giữa phòng ~0~ và phòng xa phòng ~0~ nhất, bản đồ là một cây nhị phân hoàn hảo |
| ~4~ | ~18\%~ | ~L~ bằng số hành lang giữa phòng ~0~ và phòng xa phòng ~0~ nhất, mỗi giá trị trong mảng `map` (trừ ~-1~) đều xuất hiện ít nhất hai lần |
| ~5~ | ~47\%~ | ~L~ bằng số hành lang giữa phòng ~0~ và phòng xa phòng ~0~ nhất |

Khoảng cách từ phòng ~x~ đến phòng ~0~ là số hành lang trên đường đi ngắn nhất từ phòng ~0~ đến phòng ~x~. Phòng xa phòng ~0~ nhất là phòng có khoảng cách đến phòng ~0~ lớn nhất. Bản đồ là một cây nhị phân hoàn hảo nếu mọi phòng cụt có cùng khoảng cách đến phòng ~0~, và ở mỗi phòng không phải phòng cụt, nhà khảo cổ có đúng hai hành lang để chọn (ngoài hành lang mà họ đi vào phòng đó).

## Sample Grader

Tải trình chấm mẫu [tại đây](attachments.zip).

Trình chấm mẫu (`stub.cpp`) đọc từ input chuẩn và chỉ dùng để giúp bạn khi cài đặt lời giải. Trình chấm dùng khi chấm bài khác với trình chấm mẫu, nhưng giao tiếp với lời giải của bạn theo cùng một cách.

Input của trình chấm mẫu có dạng như sau. Dòng đầu tiên chứa ba số nguyên ~N~, ~K~ và ~L~ như trong đề bài. Dòng thứ hai chứa ~N - 1~ số nguyên, số thứ ~i~ là ~\mathit{map}_i~. Giá trị ~\mathit{map}_0~ luôn là ~-1~ nên không có trong input.

Trình chấm mẫu in thông tin gỡ lỗi mỗi khi một nhà khảo cổ bắt đầu, và mỗi khi `set_light` hoặc `take_path` được gọi. Dòng cuối cùng của output là `All rooms explored successfully` nếu chiến lược của bạn khám phá được mọi phòng, ngược lại là `Not all rooms were explored`.

## Notes

Ví dụ dưới đây có input của trình chấm là:

```
7 4 2
0 0 1 1 2 2
```

Với nhà khảo cổ thứ ~1~, trình chấm gọi `archaeologist(7, 4, 2, [-1, 0, 0, 1, 1, 2, 2], 0, [0, 0])`.

| Lời gọi hàm | Giá trị trả về |
|---|---|
| `set_light(1)` | - |
| `take_path(0)` | `(1, [0, 0])` |
| `take_path(1)` | `(4, [])` |
| `set_light(2)` | - |

Với nhà khảo cổ thứ ~2~, trình chấm gọi `archaeologist(7, 4, 2, [-1, 0, 0, 1, 1, 2, 2], 1, [0, 0])`.

| Lời gọi hàm | Giá trị trả về |
|---|---|
| `set_light(0)` | - |
| `take_path(0)` | `(2, [0, 0])` |
| `set_light(1)` | - |
| `take_path(1)` | `(6, [])` |
| `set_light(1)` | - |

Với nhà khảo cổ thứ ~3~, trình chấm gọi `archaeologist(7, 4, 2, [-1, 0, 0, 1, 1, 2, 2], 0, [1, 0])`.

| Lời gọi hàm | Giá trị trả về |
|---|---|
| `set_light(2)` | - |
| `take_path(1)` | `(1, [2, 0])` |
| `set_light(0)` | - |
| `take_path(1)` | `(3, [])` |

Với nhà khảo cổ thứ ~4~, trình chấm gọi `archaeologist(7, 4, 2, [-1, 0, 0, 1, 1, 2, 2], 2, [1, 0])`.

| Lời gọi hàm | Giá trị trả về |
|---|---|
| `set_light(1)` | - |
| `take_path(0)` | `(2, [0, 1])` |
| `take_path(0)` | `(5, [])` |
| `set_light(1)` | - |

Bản đồ của khu di tích như hình dưới, lối vào nối trực tiếp với phòng ~0~:

<center><img src="images/1_p6.png" alt="Hình" width="354"></center>

Các hình tiếp theo cho biết vị trí của từng nhà khảo cổ và những thông tin họ nhận được, lúc đầu và sau mỗi lần gọi `take_path`. Các hình được xếp từ trái sang phải theo thứ tự nhà khảo cổ đi sâu dần vào di tích. Mũi tên chỉ vị trí hiện tại của nhà khảo cổ. Hình tròn đen là phòng có độ sáng ~0~, hình tròn xám là phòng có độ sáng ~1~, còn hình tròn trắng là phòng có độ sáng ~2~, mức lớn nhất cho phép. Số trong hình tròn là số hiệu phòng, dấu hỏi là những phòng mà nhà khảo cổ chưa biết số hiệu. Nhớ rằng danh sách độ sáng đưa cho chương trình của bạn có thể bị xáo trộn tùy ý.

Hình cho nhà khảo cổ thứ ~1~:

<center><img src="images/2_p7.png" alt="Hình" width="190"> <img src="images/3_p7.png" alt="Hình" width="246"> <img src="images/4_p7.png" alt="Hình" width="240"></center>

Hình cho nhà khảo cổ thứ ~2~:

<center><img src="images/5_p7.png" alt="Hình" width="190"> <img src="images/6_p7.png" alt="Hình" width="246"> <img src="images/7_p7.png" alt="Hình" width="271"></center>

Hình cho nhà khảo cổ thứ ~3~:

<center><img src="images/8_p8.png" alt="Hình" width="190"> <img src="images/9_p8.png" alt="Hình" width="246"> <img src="images/10_p8.png" alt="Hình" width="274"></center>

Hình cho nhà khảo cổ thứ ~4~:

<center><img src="images/11_p8.png" alt="Hình" width="190"> <img src="images/12_p8.png" alt="Hình" width="246"> <img src="images/13_p8.png" alt="Hình" width="238"></center>

Sau khi cả bốn nhà khảo cổ thực hiện xong chiến lược của mình, mỗi phòng đều đã được ít nhất một nhà khảo cổ khám phá.
