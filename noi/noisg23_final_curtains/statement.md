Thỏ Benson đang tổ chức một buổi biểu diễn trên máy bay của mình!

Benson có một sân khấu gồm ~n~ ô, được đánh số từ ~1~ đến ~n~ từ trái sang phải. Benson cũng có ~m~ tấm rèm, được đánh số từ ~1~ đến ~m~.

Mỗi tấm rèm đều có thể hạ xuống, và khi hạ rèm ~i~ thì các ô từ ~l_i~ đến ~r_i~ bị che. Một **cấu hình rèm** là một tập các tấm rèm được hạ xuống. Với một cấu hình rèm, ô ~x~ **bị che** khi và chỉ khi có một tấm rèm ~i~ **được hạ** sao cho ~l_i \le x \le r_i~.

Benson muốn tổ chức tổng cộng ~q~ buổi biểu diễn, được đánh số từ ~1~ đến ~q~. Với buổi biểu diễn ~j~, Benson cần một cấu hình rèm sao cho các ô từ ~s_j~ đến ~e_j~ bị che và không ô nào khác bị che. Nói chính xác hơn, với mọi ô ~x~:

- Nếu ~s_j \le x \le e_j~ thì ô ~x~ bị che.
- Ngược lại, ô ~x~ không bị che.

Với mỗi buổi biểu diễn, hãy giúp Benson xác định xem có tồn tại cấu hình rèm thỏa mãn yêu cầu hay không.

## Input

Dòng đầu tiên chứa ba số nguyên ~n~, ~m~ và ~q~ ~(1 \le n, m, q \le 5 \times 10^5)~, lần lượt là số ô, số tấm rèm và số buổi biểu diễn.

~m~ dòng tiếp theo, dòng thứ ~i~ chứa hai số nguyên ~l_i~ và ~r_i~ ~(1 \le l_i \le r_i \le n)~: rèm ~i~ che được các ô từ ~l_i~ đến ~r_i~.

~q~ dòng tiếp theo, dòng thứ ~j~ chứa hai số nguyên ~s_j~ và ~e_j~ ~(1 \le s_j \le e_j \le n)~: buổi biểu diễn ~j~ cần che các ô từ ~s_j~ đến ~e_j~.

## Output

In ra ~q~ dòng. Dòng thứ ~j~ in ra `YES` nếu có thể dùng các tấm rèm để che đúng các ô mà buổi biểu diễn ~j~ yêu cầu, ngược lại in ra `NO`.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~3\%~ | ~1 \le n, m, q \le 200~ |
| ~2~ | ~6\%~ | ~1 \le n, m, q \le 2000~ |
| ~3~ | ~15\%~ | ~1 \le n \le 2000~ |
| ~4~ | ~20\%~ | ~s_j = 1~ với mọi ~j~ |
| ~5~ | ~36\%~ | ~1 \le n, m, q \le 10^5~ |
| ~6~ | ~20\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
6 2 3
1 2
3 4
1 3
1 4
1 5
```

## Sample Output 1

```
NO
YES
NO
```

## Sample Input 2

```
10 10 10
6 9
6 7
1 6
10 10
5 9
3 9
2 10
5 7
9 10
5 10
7 8
4 7
1 6
2 7
3 9
7 7
2 9
4 9
6 6
5 7
```

## Sample Output 2

```
NO
NO
YES
NO
YES
NO
NO
NO
NO
YES
```

## Notes

Ở ví dụ ~1~, Benson có ~6~ ô và ~2~ tấm rèm. Rèm ~1~ che ô ~1~ và ô ~2~, còn rèm ~2~ che ô ~3~ và ô ~4~.

Không thể che đúng các ô từ ~1~ đến ~3~, và cũng không thể che đúng các ô từ ~1~ đến ~5~. Tuy nhiên, Benson có thể dùng cả hai tấm rèm để che đúng các ô từ ~1~ đến ~4~.
