Vương quốc JOI gồm ~N~ hòn đảo, được đánh số từ ~1~ đến ~N~. Hiện tại giữa các đảo chưa có cây cầu nào, nên cuộc sống của người dân rất bất tiện.

Bạn là bộ trưởng của Vương quốc JOI và quyết định cho xây cầu mới, coi đây là một dự án quốc gia. Có ~M~ phương án xây cầu, phương án thứ ~j~ là xây một cây cầu hai chiều nối đảo ~A_j~ và đảo ~B_j~, với chi phí ~C_j~. Dữ liệu đảm bảo ~C_1, C_2, \ldots, C_M~ đôi một phân biệt, và nếu thực hiện tất cả các phương án thì mọi đảo đều đi lại được với nhau qua các cây cầu.

Vì ngân sách có hạn, bạn quyết định thực hiện dự án như sau:

1. Chọn một đảo ~s~ trong ~N~ đảo làm thủ đô.
2. Thực hiện ~N - 1~ lần thao tác sau:
    - Trước mỗi lần thao tác, gọi các đảo có thể đi đến từ thủ đô qua một số cây cầu là **đảo gần**, các đảo còn lại là **đảo xa**. Trong các phương án mà cây cầu có một đầu là đảo gần, đầu kia là đảo xa, chọn và thực hiện phương án rẻ nhất.
3. Sau ~N - 1~ lần thao tác, dự án kết thúc.

Với các điều kiện trên, có thể chứng minh rằng:

- Ở mỗi lần thao tác luôn có phương án để chọn, và phương án được thực hiện là duy nhất.
- Khi dự án kết thúc, mọi đảo đều đi lại được với nhau qua các cây cầu.

Một người đang cân nhắc chuyển đến sống ở một trong ~Q~ đảo ~X_1, X_2, \ldots, X_Q~ và muốn dựa vào **độ bất tiện** của các đảo để chọn nơi ở. Độ bất tiện của đảo ~i~ được định nghĩa như sau:

- Khi thực hiện dự án với thủ đô là đảo ~s~, gọi ~D_{s,i}~ là số phương án xây cầu đã được thực hiện cho đến khi từ thủ đô có thể đi đến đảo ~i~. Riêng khi ~s = i~ thì ~D_{s,i} = 0~.
- Độ bất tiện của đảo ~i~ là tổng các giá trị ~D_{s,i}~ với mọi ~s~.

Hãy tính độ bất tiện của từng đảo ~X_1, X_2, \ldots, X_Q~.

## Input

Dòng đầu tiên chứa ba số nguyên ~N~, ~M~ và ~Q~ ~(2 \le N \le 3 \cdot 10^5, 1 \le M \le 6 \cdot 10^5, 1 \le Q \le N)~.

Dòng thứ ~j~ trong ~M~ dòng tiếp theo chứa ba số nguyên ~A_j~, ~B_j~ và ~C_j~ ~(1 \le A_j < B_j \le N, 1 \le C_j \le 10^9)~.

Dòng thứ ~k~ trong ~Q~ dòng tiếp theo chứa số nguyên ~X_k~ ~(1 \le X_k \le N)~. Dữ liệu đảm bảo ~X_1, X_2, \ldots, X_Q~ đôi một phân biệt.

## Output

In ra ~Q~ dòng, dòng thứ ~k~ là độ bất tiện của đảo ~X_k~.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~5\%~ | ~N \le 2\,000~, ~M \le 2\,000~ |
| ~2~ | ~8\%~ | ~N \le 2\,000~ |
| ~3~ | ~9\%~ | ~M = N - 1~, ~A_j = j~ và ~B_j = j + 1~ với mọi ~j~, ~Q = 1~ |
| ~4~ | ~18\%~ | ~M = N - 1~, ~A_j = j~ và ~B_j = j + 1~ với mọi ~j~ |
| ~5~ | ~28\%~ | ~Q = 1~ |
| ~6~ | ~32\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
4 5 2
1 3 2
1 4 4
2 3 1
2 4 5
3 4 3
1
3
```

## Sample Output 1

```
7
3
```

## Sample Input 2

```
5 4 5
1 2 3
2 3 1
3 4 4
4 5 2
1
2
3
4
5
```

## Sample Output 2

```
12
8
7
10
13
```

## Sample Input 3

```
10 20 1
1 2 808642746
1 3 990324141
1 4 69919024
1 5 794837863
3 6 84751636
1 7 491226767
3 8 314795065
1 9 347506932
1 10 709806198
2 3 103026123
9 10 270175384
4 8 133038160
4 10 592110162
2 10 708615085
6 10 262209760
5 10 75049025
7 9 367273075
6 9 264231132
3 10 909786421
2 7 135810916
10
```

## Sample Output 3

```
43
```

## Notes

Ở ví dụ ~1~, xét trường hợp thực hiện dự án với thủ đô là đảo ~1~. Khi đó các phương án xây cầu được thực hiện như sau:

1. Phương án ~1~ được thực hiện, từ thủ đô giờ đã đi được đến đảo ~3~.
2. Phương án ~3~ được thực hiện, từ thủ đô giờ đã đi được đến đảo ~2~.
3. Phương án ~5~ được thực hiện, từ thủ đô giờ đã đi được đến đảo ~4~.

Do đó ~D_{1,1} = 0~, ~D_{1,2} = 2~, ~D_{1,3} = 1~, ~D_{1,4} = 3~.

Vì ~D_{2,1} = 2~, ~D_{3,1} = 2~, ~D_{4,1} = 3~ nên độ bất tiện của đảo ~1~ là

$$D_{1,1} + D_{2,1} + D_{3,1} + D_{4,1} = 0 + 2 + 2 + 3 = 7.$$

Tương tự, vì ~D_{2,3} = 1~, ~D_{3,3} = 0~, ~D_{4,3} = 1~ nên độ bất tiện của đảo ~3~ là

$$D_{1,3} + D_{2,3} + D_{3,3} + D_{4,3} = 1 + 1 + 0 + 1 = 3.$$
