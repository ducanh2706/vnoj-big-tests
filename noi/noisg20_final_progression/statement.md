Damian đang làm một trò chơi điện tử! Trò chơi gồm ~N~ màn, ban đầu màn thứ ~i~ có độ khó ~D_i~. Với thiết kế tân tiến bậc nhất, trò chơi có thể được chơi theo chiều xuôi lẫn chiều ngược. Damian cũng muốn người chơi cảm nhận được mình đang tiến bộ, tức là độ khó phải tăng đều. Vì vậy, Damian thực hiện một loạt thao tác.

Có hai loại thao tác. Loại thứ nhất là thao tác *vá*, cho bởi bốn số nguyên ~L~, ~R~, ~S~ và ~C~: độ khó ~D_i~ của mỗi màn ~i~ với ~L \le i \le R~ được tăng thêm ~S + (i - L) \times C~.

Loại thứ hai là thao tác *ghi đè*, cho bởi bốn số nguyên ~L~, ~R~, ~S~ và ~C~: độ khó ~D_i~ của mỗi màn ~i~ với ~L \le i \le R~ được gán bằng ~S + (i - L) \times C~.

Damian quy định một dãy các màn liên tiếp là một *đoạn chơi được* khi và chỉ khi độ khó của chúng **thay đổi** đều (dù sao người chơi cũng luôn có thể chơi ngược lại)! Nói cách khác, các màn từ ~a~ đến ~b~ với ~1 \le a \le b \le N~ tạo thành một đoạn chơi được khi và chỉ khi ~D_{i+1} - D_i = k~ với mọi ~a \le i < b~, trong đó ~k~ là một số nguyên nào đó (có thể ~k \le 0~). Một màn đứng riêng cũng là một đoạn chơi được có độ dài ~1~.

Thỉnh thoảng, Damian thực hiện một truy vấn *đánh giá*, cho bởi hai số nguyên ~L~ và ~R~: anh muốn biết độ dài của đoạn chơi được dài nhất nằm trong các màn từ ~L~ đến ~R~ tại thời điểm đó.

Tiếc là các thao tác của Damian chưa chắc đã làm trò chơi hay hơn. Vì vậy, anh cần bạn giúp trả lời các truy vấn để có thể làm ra trò chơi tốt nhất.

## Input

Dòng đầu tiên chứa hai số nguyên ~N~ và ~Q~ ~(1 \le N, Q \le 3 \times 10^5)~: ~N~ là số màn, ~Q~ là tổng số thao tác và truy vấn.

Dòng thứ hai chứa ~N~ số nguyên ~D_1, \ldots, D_N~ ~(-10^6 \le D_i \le 10^6)~.

~Q~ dòng tiếp theo, mỗi dòng mô tả một thao tác hoặc một truy vấn:

- Nếu dòng bắt đầu bằng số `1`, bốn số nguyên tiếp theo là ~L~, ~R~, ~S~ và ~C~ ~(1 \le L \le R \le N, -10^6 \le S, C \le 10^6)~, mô tả một thao tác *vá*.
- Nếu dòng bắt đầu bằng số `2`, bốn số nguyên tiếp theo là ~L~, ~R~, ~S~ và ~C~ ~(1 \le L \le R \le N, -10^6 \le S, C \le 10^6)~, mô tả một thao tác *ghi đè*.
- Nếu dòng bắt đầu bằng số `3`, hai số nguyên tiếp theo là ~L~ và ~R~ ~(1 \le L \le R \le N)~, mô tả một truy vấn *đánh giá*.

Với các giới hạn trên, dữ liệu đảm bảo ~D_i~ luôn nằm trong phạm vi số nguyên có dấu ~64~ bit tại mọi thời điểm.

## Output

Với mỗi truy vấn *đánh giá*, in ra trên một dòng một số nguyên là độ dài của đoạn chơi được dài nhất nằm trong các màn từ ~L~ đến ~R~ tại thời điểm đó.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~9\%~ | ~L = 1~, ~R = N~ trong mọi thao tác và truy vấn |
| ~2~ | ~15\%~ | ~1 \le N, Q \le 10^3~ |
| ~3~ | ~35\%~ | Không có thao tác *vá* hay *ghi đè* |
| ~4~ | ~11\%~ | ~L = R~ trong mọi thao tác |
| ~5~ | ~13\%~ | Không có thao tác *ghi đè* |
| ~6~ | ~17\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
10 6
1 2 3 4 1 2 3 4 5 5
3 1 10
1 1 4 -1 -1
3 1 10
3 9 10
2 5 10 -2 -2
3 1 10
```

## Sample Output 1

```
5
6
2
7
```

## Sample Input 2

```
10 5
1 2 3 4 1 2 3 4 5 5
3 1 10
1 1 10 1 2
3 1 10
2 1 10 3 4
3 1 10
```

## Sample Output 2

```
5
5
10
```

## Sample Input 3

```
10 5
1 2 3 4 1 2 3 4 5 5
3 1 4
3 4 5
3 2 4
3 5 9
3 10 10
```

## Sample Output 3

```
4
2
3
5
1
```

## Sample Input 4

```
10 5
1 2 3 4 1 2 3 4 5 5
2 10 10 6 1
3 5 10
1 5 5 4 1
3 1 5
3 1 6
```

## Sample Output 4

```
6
5
5
```

## Sample Input 5

```
10 5
1 2 3 4 1 2 3 4 5 5
1 1 4 -1 -1
3 1 5
3 4 5
1 5 10 -1 -1
3 1 10
```

## Sample Output 5

```
4
2
9
```

## Notes

Ở ví dụ ~1~:

- Ở truy vấn *đánh giá* thứ nhất, các màn từ ~5~ đến ~9~ tạo thành đoạn chơi được dài nhất (với ~k = 1~).
- Sau thao tác *vá*, độ khó các màn trở thành ~0, 0, 0, 0, 1, 2, 3, 4, 5, 5~.
- Ở truy vấn *đánh giá* thứ hai, các màn từ ~4~ đến ~9~ tạo thành đoạn chơi được dài nhất (với ~k = 1~).
- Ở truy vấn *đánh giá* thứ ba, các màn từ ~9~ đến ~10~ tạo thành đoạn chơi được dài nhất (với ~k = 0~), vì ta chỉ xét các màn từ ~L = 9~ đến ~R = 10~.
- Sau thao tác *ghi đè*, độ khó các màn trở thành ~0, 0, 0, 0, -2, -4, -6, -8, -10, -12~.
- Ở truy vấn *đánh giá* cuối cùng, các màn từ ~4~ đến ~10~ tạo thành đoạn chơi được dài nhất (với ~k = -2~).

Ở ví dụ ~4~, lưu ý rằng khi ~L = R~ thì ~C~ chưa chắc bằng ~0~, nhưng giá trị của ~C~ không ảnh hưởng đến thao tác.
