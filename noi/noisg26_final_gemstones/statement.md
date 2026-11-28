Bạn đang chơi một trò chơi giải đố với ~n~ viên đá quý xếp thành một hàng, được đánh số từ ~1~ đến ~n~ từ trái sang phải. Viên đá thứ ~i~ có màu ~c_i~.

Ở mỗi lượt, bạn có thể chọn hai viên đá kề nhau có cùng màu và xoá chúng đi. Sau đó, các viên đá ở hai bên dồn lại để lấp chỗ trống, và có thể tạo ra những cặp kề nhau mới.

Có ~q~ tình huống độc lập. Trong tình huống thứ ~j~, bạn chỉ xét các viên đá từ viên thứ ~l_j~ đến viên thứ ~r_j~. Nếu xoá một cách tối ưu, số viên đá còn lại ít nhất là bao nhiêu?

## Input

Dòng đầu tiên chứa hai số nguyên ~n~ và ~q~ ~(1 \le n \le 10^6, 1 \le q \le 5 \times 10^5)~.

Dòng thứ hai chứa ~n~ số nguyên ~c_1, c_2, \ldots, c_n~ ~(1 \le c_i \le 10^9)~.

~q~ dòng tiếp theo, dòng thứ ~j~ chứa hai số nguyên ~l_j~ và ~r_j~ ~(1 \le l_j \le r_j \le n)~.

## Output

In ra ~q~ dòng, dòng thứ ~j~ chứa một số nguyên là đáp án của tình huống thứ ~j~.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~2\%~ | ~c_1 = c_2 = \cdots = c_n~ |
| ~2~ | ~5\%~ | Các viên đá cùng màu nằm liên tiếp nhau (nếu ~c_i = c_j~ và ~i < j~ thì ~c_i = c_{i+1} = \cdots = c_j~) |
| ~3~ | ~9\%~ | ~n, q \le 2000~ |
| ~4~ | ~4\%~ | ~l_j = 1~ với mọi ~j~ |
| ~5~ | ~8\%~ | Mỗi màu có đúng hai viên đá |
| ~6~ | ~16\%~ | ~c_i \le 2~ với mọi ~i~ |
| ~7~ | ~18\%~ | ~n, q \le 10^5~ |
| ~8~ | ~15\%~ | ~n, q \le 3 \times 10^5~ |
| ~9~ | ~23\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
8 4
3 3 3 2 2 3 4 7
1 3
3 6
1 7
5 8
```

## Sample Output 1

```
1
0
1
4
```

## Sample Input 2

```
6 3
2 1 1 2 2 1
1 6
1 4
3 6
```

## Sample Output 2

```
2
0
0
```

## Notes

Ở ví dụ ~1~, ~n = 8~ viên đá được vẽ như hình dưới đây.

<center><img src="images/1_p16.png" alt="Hình" width="504"></center>

Trong tình huống thứ nhất, chỉ xét ba viên đá đầu tiên. Xoá hai viên kề nhau bất kì thì còn lại đúng một viên, và sau đó không xoá được nữa. Vậy đáp án là ~1~.

Trong tình huống thứ hai, có thể xoá như sau và không còn viên nào:

<center><img src="images/2_p16.png" alt="Hình" width="504"></center>

Trong tình huống thứ ba, có thể xoá như sau và còn lại một viên:

<center><img src="images/3_p16.png" alt="Hình" width="504"></center>

Trong tình huống thứ tư, không xoá được viên nào. Vậy đáp án là ~4~.
