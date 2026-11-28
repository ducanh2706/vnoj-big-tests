JOI-kun mở một cửa hàng đá quý. Có ~N~ khách hàng, đánh số từ ~1~ đến ~N~, muốn đến mua đá quý. Khách ~i~ có thể đến cửa hàng vào bất kì lúc nào từ thời điểm ~L_i~ đến ~R_i~, và muốn mua ~C_i~ viên đá quý.

JOI-kun bận nên không thể lúc nào cũng mở cửa hàng. Vì vậy cậu nghĩ ra ~M~ phương án mở cửa, đánh số từ ~1~ đến ~M~. Theo phương án ~j~, cửa hàng mở cửa từ thời điểm ~S_j - 0.1~ đến thời điểm ~T_j + 0.1~. Với mỗi phương án, nếu cửa hàng mở cửa vào một lúc nào đó trong khoảng thời gian khách ~i~ có thể đến thì khách ~i~ sẽ đến và mua ~C_i~ viên đá quý. Ngược lại, khách ~i~ không đến và không mua gì. Cửa hàng luôn có đủ đá quý để bán.

Với mỗi phương án, hãy tính tổng số viên đá quý bán được.

## Input

Dòng đầu tiên chứa số nguyên ~N~ ~(1 \le N \le 3 \cdot 10^5)~.

Dòng thứ ~i~ trong ~N~ dòng tiếp theo chứa ba số nguyên ~L_i~, ~R_i~ và ~C_i~ ~(1 \le L_i < R_i \le 10^6, 1 \le C_i \le 10^9)~.

Dòng tiếp theo chứa số nguyên ~M~ ~(1 \le M \le 3 \cdot 10^5)~.

Dòng thứ ~j~ trong ~M~ dòng tiếp theo chứa hai số nguyên ~S_j~ và ~T_j~ ~(1 \le S_j \le T_j \le 10^6)~.

## Output

In ra ~M~ dòng, dòng thứ ~j~ là tổng số viên đá quý bán được theo phương án ~j~.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~12\%~ | ~N \le 1\,000~, ~M \le 1\,000~ |
| ~2~ | ~17\%~ | ~S_j = T_j~ với mọi ~j~ |
| ~3~ | ~21\%~ | ~S_j = 1~ với mọi ~j~ |
| ~4~ | ~23\%~ | ~S_j \le S_{j+1}~ và ~T_j \le T_{j+1}~ với mọi ~j < M~ |
| ~5~ | ~27\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
3
3 4 10
5 8 20
6 10 30
3
4 6
1 2
6 8
```

## Sample Output 1

```
60
0
50
```

## Sample Input 2

```
4
10 90 1
40 60 2
10 20 4
80 90 8
3
1 15
1 60
1 100
```

## Sample Output 2

```
5
7
15
```

## Sample Input 3

```
10
55 882 861052753
104 734 331227764
492 694 240198464
481 506 377367203
131 185 327968773
124 129 970226535
92 125 133053911
356 442 758055457
21 759 730522637
259 481 948997757
9
50 287
510 735
158 431
113 768
328 894
783 881
163 692
42 862
43 752
```

## Sample Output 3

```
4303050130
2163001618
3957825141
5678671254
4247422035
861052753
4575390808
5678671254
5678671254
```

## Notes

Ở ví dụ ~1~, phương án ~1~ mở cửa từ thời điểm ~3.9~ đến thời điểm ~6.1~. Khách ~1~ có thể mua đá quý vào thời điểm ~4~, khách ~2~ vào thời điểm ~5~ và khách ~3~ vào thời điểm ~6~, nên cửa hàng bán được tổng cộng ~10 + 20 + 30 = 60~ viên.

Phương án ~2~ mở cửa từ thời điểm ~0.9~ đến thời điểm ~2.1~. Không khách nào có thể đến vào lúc cửa hàng đang mở, nên cửa hàng bán được ~0~ viên.

Phương án ~3~ mở cửa từ thời điểm ~5.9~ đến thời điểm ~8.1~. Khách ~2~ và khách ~3~ đều có thể mua đá quý vào thời điểm ~7~, nên cửa hàng bán được ~20 + 30 = 50~ viên.

Ở ví dụ ~2~, với phương án ~1~, khách ~1~ và khách ~3~ mua được đá quý, tổng cộng ~1 + 4 = 5~ viên. Với phương án ~2~, khách ~1~, ~2~ và ~3~ mua được đá quý, tổng cộng ~1 + 2 + 4 = 7~ viên. Với phương án ~3~, tất cả khách hàng đều mua được đá quý, tổng cộng ~1 + 2 + 4 + 8 = 15~ viên.
