La Paz, thủ đô của Bolivia, là một thành phố du lịch nổi tiếng với hệ thống cáp treo Mi Teleférico. Bạn đang du lịch ở La Paz và muốn ghé được càng nhiều điểm tham quan càng tốt. Trong bài này, ta xét một tình huống đã được đơn giản hóa như sau.

Ở La Paz có ~N~ ga cáp treo, được đánh số từ ~1~ đến ~N~ theo thứ tự độ cao tăng dần. Có ~M~ tuyến cáp treo **một chiều**, đánh số từ ~1~ đến ~M~, và ~P~ công ty cáp treo, đánh số từ ~1~ đến ~P~. Tuyến ~i~ chạy từ ga ~A_i~ đến ga ~B_i~ và do công ty ~C_i~ quản lý. Mỗi tuyến luôn chạy từ ga thấp hơn lên ga cao hơn, tức là ~A_i < B_i~.

Để thuận tiện cho người đi lại, sở giao thông La Paz phát hành vé đi không giới hạn. Mỗi vé ghi hai số nguyên ~l, r~ thỏa mãn ~1 \le l \le r \le P~, gọi là vé ~(l, r)~. Người cầm vé ~(l, r)~ được đi mọi tuyến ~i~ có ~l \le C_i \le r~.

Có ~Q~ du khách đến La Paz, được đánh số từ ~1~ đến ~Q~. Du khách ~j~ có vé ~(L_j, R_j)~ và ~X_j~ boliviano tiền mặt.

Mục tiêu của mỗi du khách là có thể đi từ ga ~1~ đến mọi ga khác chỉ bằng các tuyến mà vé của mình cho phép. Để đạt mục tiêu này, du khách ~j~ có thể đổi vé theo cách sau, nhưng mỗi du khách chỉ được đổi nhiều nhất một lần:

1. Chọn hai số nguyên ~l', r'~ thỏa mãn ~1 \le l' \le r' \le P~.
2. Đổi vé ~(L_j, R_j)~ lấy vé ~(l', r')~, mất phí ~|L_j - l'| + |R_j - r'|~ boliviano.

Với mỗi du khách, hãy cho biết người đó có đạt được mục tiêu với số tiền mình có hay không.

## Input

Dòng đầu tiên chứa ba số nguyên ~N~, ~M~ và ~P~ ~(2 \le N \le 3 \cdot 10^5, 1 \le M \le 3 \cdot 10^5, 1 \le P \le 10^9)~.

Dòng thứ ~i~ trong ~M~ dòng tiếp theo chứa ba số nguyên ~A_i~, ~B_i~ và ~C_i~ ~(1 \le A_i < B_i \le N, 1 \le C_i \le P)~.

Dòng tiếp theo chứa số nguyên ~Q~ ~(1 \le Q \le 4 \cdot 10^5)~.

Dòng thứ ~j~ trong ~Q~ dòng tiếp theo chứa ba số nguyên ~L_j~, ~R_j~ và ~X_j~ ~(1 \le L_j \le R_j \le P, 0 \le X_j \le 10^9)~.

## Output

In ra ~Q~ dòng. Dòng thứ ~j~ in ra `Yes` nếu du khách ~j~ có thể đạt được mục tiêu, ngược lại in ra `No`.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~7\%~ | ~N \le 50~, ~M \le 50~, ~Q \le 50~, ~X_j = 0~ với mọi ~j~ |
| ~2~ | ~8\%~ | ~P \le 10~ |
| ~3~ | ~11\%~ | ~P \le 100~ |
| ~4~ | ~23\%~ | ~P \le 3 \cdot 10^5~, ~X_j = 0~ với mọi ~j~ |
| ~5~ | ~9\%~ | ~P \le 3 \cdot 10^5~ |
| ~6~ | ~22\%~ | ~N \le 8\,000~, ~M \le 8\,000~ |
| ~7~ | ~20\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
4 6 10
1 2 3
2 4 7
1 2 6
2 3 5
3 4 2
3 4 8
4
3 7 0
5 6 0
3 4 0
1 9 0
```

## Sample Output 1

```
Yes
No
No
Yes
```

## Sample Input 2

```
4 6 10
1 2 3
2 4 7
1 2 6
2 3 5
3 4 2
3 4 8
3
5 6 10
3 4 1
7 8 3
```

## Sample Output 2

```
Yes
No
Yes
```

## Sample Input 3

```
3 1 1000000000
1 2 6
1
1 1000000000 1000000000
```

## Sample Output 3

```
No
```

## Sample Input 4

```
5 9 2000
2 3 1814
2 3 457
1 2 1226
3 4 1354
1 5 1050
1 2 1725
2 3 1383
1 5 1626
1 4 1795
5
850 1872 128
82 428 1217
487 924 573
1639 1926 202
202 420 25
```

## Sample Output 4

```
Yes
Yes
Yes
Yes
No
```

## Notes

Ở ví dụ ~1~, du khách ~1~ ban đầu có vé ~(3, 7)~ và ~0~ boliviano. Người này đạt được mục tiêu mà không cần đổi vé. Vé ~(3, 7)~ cho phép đi ~4~ tuyến ~1, 2, 3, 4~, và dùng ~4~ tuyến này có thể đi từ ga ~1~ đến các ga khác như sau:

- Đi ~1 \to 2~ bằng tuyến ~3~.
- Đi ~1 \to 2 \to 3~ bằng các tuyến ~1, 4~ theo thứ tự đó.
- Đi ~1 \to 2 \to 4~ bằng các tuyến ~3, 2~ theo thứ tự đó.

Vì vậy dòng thứ nhất in ra `Yes`.

Du khách ~2~ ban đầu có vé ~(5, 6)~ và ~0~ boliviano. Người này không thể đạt được mục tiêu. Vé ~(5, 6)~ chỉ cho phép đi ~2~ tuyến ~3, 4~, mà dùng hai tuyến này thì không thể đi từ ga ~1~ đến ga ~4~. Hơn nữa, du khách ~2~ chỉ có ~0~ boliviano nên không thể đổi sang vé khác. Vì vậy dòng thứ hai in ra `No`.

Du khách ~3~ không đạt được mục tiêu, còn du khách ~4~ thì đạt được, nên dòng thứ ba in ra `No` và dòng thứ tư in ra `Yes`.

Ở ví dụ ~2~, thông tin về các ga và các tuyến giống ví dụ ~1~. Du khách ~1~ ban đầu có vé ~(5, 6)~ và ~10~ boliviano. Người này có thể đạt được mục tiêu bằng cách đổi vé như sau:

1. Chọn ~l' = 1~, ~r' = 5~.
2. Đổi vé ~(5, 6)~ lấy vé ~(1, 5)~, mất phí ~|5 - 1| + |6 - 5| = 5~ boliviano.

Vì vậy dòng thứ nhất in ra `Yes`.

Du khách ~2~ ban đầu có vé ~(3, 4)~ và ~1~ boliviano. Dù đổi vé thế nào, người này cũng không đạt được mục tiêu, nên dòng thứ hai in ra `No`. Du khách ~3~ đạt được mục tiêu nên dòng thứ ba in ra `Yes`.

Ở ví dụ ~3~, các tuyến đã cho không thể đưa du khách từ ga ~1~ đến ga ~3~, nên dù cầm vé nào thì du khách cũng không đạt được mục tiêu.
