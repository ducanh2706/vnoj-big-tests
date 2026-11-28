Bạn có ~N~ tấm gạch men, được đánh số từ ~1~ đến ~N~. Mỗi tấm có mặt trước và mặt sau, mỗi mặt có màu đen hoặc màu trắng. Ta kí hiệu màu đen bằng chữ `B` và màu trắng bằng chữ `W`. Mặt trước của tấm gạch ~i~ có màu ~S_i~, mặt sau có màu ~T_i~.

Uzbekistan là đất nước nổi tiếng với những công trình kiến trúc lịch sử được trang trí bằng gạch men. Trong chuyến đi thăm các thánh đường Hồi giáo và trường madrasa ở Uzbekistan, bạn say mê vẻ đẹp của chúng đến mức mua về một cỗ máy ghép gạch kì lạ. Cỗ máy có hai bệ, một bên trái và một bên phải. Đặt lên mỗi bệ một tấm gạch, bạn sẽ đổi được hai tấm đó lấy một tấm gạch mới. Nếu tấm ở bệ trái là ~a~ và tấm ở bệ phải là ~b~ thì tấm gạch mới ~c~ có:

- Mặt trước màu đen nếu mặt sau của ~a~ và mặt trước của ~b~ cùng màu, ngược lại mặt trước của ~c~ màu trắng.
- Mặt sau màu đen nếu mặt trước của ~a~ và mặt sau của ~b~ cùng màu, ngược lại mặt sau của ~c~ màu trắng.

Trong ~Q~ ngày tới, mỗi ngày bạn sẽ làm một trong hai việc sau:

- Sơn lại tấm gạch ~X_j~: mặt trước thành màu ~Y_j~, mặt sau thành màu ~Z_j~.
- Xếp các tấm gạch ~L_j, L_j + 1, \ldots, R_j~ theo đúng thứ tự đó thành một hàng từ trái sang phải, rồi kiểm tra xem có thể thực hiện thao tác dưới đây không quá ~R_j - L_j~ lần để trong hàng có đúng ~M_j~ tấm gạch mặt trước màu trắng hay không. Bạn chỉ kiểm tra chứ không thật sự dùng máy, nên các tấm gạch không thay đổi.
    - Chọn hai tấm gạch kề nhau và lấy chúng ra khỏi hàng. Đặt tấm bên trái lên bệ trái, tấm bên phải lên bệ phải và đổi lấy một tấm gạch mới, rồi đặt tấm mới vào đúng chỗ của hai tấm cũ trong hàng.

Hãy cho biết kết quả của từng lần kiểm tra.

## Input

Dòng đầu tiên chứa số nguyên ~N~ ~(1 \le N \le 3 \cdot 10^5)~.

Dòng thứ hai chứa xâu ~S~ độ dài ~N~ gồm các kí tự `B` và `W`.

Dòng thứ ba chứa xâu ~T~ độ dài ~N~ gồm các kí tự `B` và `W`.

Dòng thứ tư chứa số nguyên ~Q~ ~(1 \le Q \le 3 \cdot 10^5)~.

Dòng thứ ~j~ trong ~Q~ dòng tiếp theo mô tả việc bạn làm vào ngày thứ ~j~, gồm các số nguyên và kí tự cách nhau bởi dấu cách. Số đầu tiên trên dòng là số nguyên ~P_j~, bằng ~1~ hoặc ~2~.

- Nếu ~P_j = 1~, tiếp theo là số nguyên ~X_j~ ~(1 \le X_j \le N)~ và hai kí tự ~Y_j~, ~Z_j~, mỗi kí tự là `B` hoặc `W`. Khi đó, ngày thứ ~j~ bạn sơn lại tấm gạch ~X_j~.
- Nếu ~P_j = 2~, tiếp theo là ba số nguyên ~L_j~, ~R_j~ và ~M_j~ ~(1 \le L_j \le R_j \le N, 0 \le M_j \le R_j - L_j + 1)~. Khi đó, ngày thứ ~j~ bạn kiểm tra hàng gạch từ ~L_j~ đến ~R_j~ với số ~M_j~.

## Output

Với mỗi ~j~ mà ~P_j = 2~, theo thứ tự ~j~ tăng dần, in ra trên một dòng `Yes` nếu có thể làm cho trong hàng có đúng ~M_j~ tấm gạch mặt trước màu trắng, ngược lại in ra `No`.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~6\%~ | ~N \le 6~ |
| ~2~ | ~10\%~ | ~N \le 100~, ~P_j = 2~ với mọi ~j~ |
| ~3~ | ~9\%~ | ~N \le 500~, ~P_j = 2~ với mọi ~j~ |
| ~4~ | ~8\%~ | ~N \le 1\,700~, ~P_j = 2~ với mọi ~j~ |
| ~5~ | ~23\%~ | ~N \le 10^4~, ~Q \le 10^4~ |
| ~6~ | ~14\%~ | ~N \le 10^5~, ~Q \le 10^5~ |
| ~7~ | ~30\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
4
WBWB
BWBB
5
2 3 4 1
2 1 2 0
1 3 B B
2 3 4 2
2 2 4 1
```

## Sample Output 1

```
Yes
Yes
No
Yes
```

## Sample Input 2

```
6
BWBWWB
WBWBBB
8
2 1 3 2
2 2 6 0
2 1 5 3
2 3 3 0
2 3 4 1
2 5 6 2
2 2 6 4
2 1 4 2
```

## Sample Output 2

```
No
Yes
Yes
Yes
Yes
No
No
Yes
```

## Notes

Ở ví dụ ~1~, vào ngày thứ ~1~, các tấm gạch ~3~, ~4~ được xếp theo thứ tự này thành một hàng từ trái sang phải. Nếu không thực hiện thao tác nào thì chỉ tấm gạch ~3~ có mặt trước màu trắng, nên trong hàng đã có đúng ~1~ tấm gạch mặt trước màu trắng và ta in ra `Yes`.

Vào ngày thứ ~2~, các tấm gạch ~1~, ~2~ được xếp theo thứ tự này thành một hàng từ trái sang phải. Nếu chọn tấm gạch ~1~ và tấm gạch ~2~ rồi thực hiện thao tác một lần thì trong hàng chỉ còn một tấm gạch, có cả mặt trước và mặt sau màu đen. Như vậy có thể làm cho trong hàng có đúng ~0~ tấm gạch mặt trước màu trắng, nên in ra `Yes`.

Vào ngày thứ ~3~, tấm gạch ~3~ được sơn lại, cả mặt trước và mặt sau đều màu đen.

Vào ngày thứ ~4~, các tấm gạch ~3~, ~4~ được xếp theo thứ tự này thành một hàng từ trái sang phải. Có thể chứng minh rằng dù thực hiện thao tác thế nào cũng không thể làm cho trong hàng có đúng ~2~ tấm gạch mặt trước màu trắng, nên in ra `No`.

Vào ngày thứ ~5~, các tấm gạch ~2~, ~3~, ~4~ được xếp theo thứ tự này thành một hàng từ trái sang phải. Nếu chọn tấm gạch ~3~ và tấm gạch ~4~ rồi thực hiện thao tác một lần thì trong hàng còn hai tấm gạch: tấm bên trái là tấm gạch ~2~, còn tấm bên phải có cả mặt trước và mặt sau màu đen. Thực hiện thêm một lần thao tác với hai tấm gạch này thì trong hàng chỉ còn một tấm gạch, có mặt trước màu trắng và mặt sau màu đen. Như vậy có thể làm cho trong hàng có đúng ~1~ tấm gạch mặt trước màu trắng, nên in ra `Yes`.
