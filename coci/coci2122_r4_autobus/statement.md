Một đất nước có ~n~ thành phố, nối với nhau bằng ~m~ tuyến xe buýt. Tuyến thứ ~i~ chạy từ thành phố ~a_i~ đến thành phố ~b_i~ và mất ~t_i~ phút.

Ema rất thích đi du lịch nhưng lại ngại đổi xe, nên trong chuyến đi của mình cô chỉ muốn đi **không quá** ~k~ tuyến xe buýt khác nhau.

Hãy giúp Ema trả lời ~q~ câu hỏi có dạng: "Đi từ thành phố ~c_j~ đến thành phố ~d_j~ bằng không quá ~k~ tuyến xe buýt khác nhau thì mất ít nhất bao nhiêu phút?"

## Input

Dòng đầu tiên chứa hai số nguyên dương ~n~ và ~m~ ~(2 \le n \le 70, 1 \le m \le 10^6)~, số thành phố và số tuyến xe buýt.

Dòng thứ ~i~ trong ~m~ dòng tiếp theo chứa ba số nguyên dương ~a_i~, ~b_i~ và ~t_i~ ~(1 \le a_i, b_i \le n, 1 \le t_i \le 10^6)~, lần lượt là thành phố đầu, thành phố cuối và thời gian đi của tuyến thứ ~i~.

Dòng tiếp theo chứa hai số nguyên dương ~k~ và ~q~ ~(1 \le k \le 10^9, 1 \le q \le n^2)~, số tuyến xe buýt tối đa được đi và số câu hỏi.

Dòng thứ ~j~ trong ~q~ dòng tiếp theo chứa hai số nguyên dương ~c_j~ và ~d_j~ ~(1 \le c_j, d_j \le n)~, hai thành phố của câu hỏi thứ ~j~.

## Output

In ra ~q~ dòng. Dòng thứ ~j~ chứa thời gian đi ngắn nhất của câu hỏi thứ ~j~, hoặc `-1` nếu không có cách đi nào thỏa mãn yêu cầu.

## Scoring

- ~6~ test đầu tiên có ~k \le n \le 7~.
- ~7~ test tiếp theo có ~k \le 3~.
- ~26~ test tiếp theo có ~k \le n~.
- ~26~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
4 7
1 2 1
1 4 10
2 3 1
2 4 5
3 2 2
3 4 1
4 3 2
1 3
1 4
4 2
3 3
```

## Sample Output 1

```
10
-1
0
```

## Sample Input 2

```
4 7
1 2 1
1 4 10
2 3 1
2 4 5
3 2 2
3 4 1
4 3 2
2 3
1 4
4 2
3 3
```

## Sample Output 2

```
6
4
0
```

## Sample Input 3

```
4 7
1 2 1
1 4 10
2 3 1
2 4 5
3 2 2
3 4 1
4 3 2
3 3
1 4
4 2
3 3
```

## Sample Output 3

```
3
4
0
```

## Notes

Đáp án của câu hỏi đầu tiên trong mỗi ví dụ được đánh dấu trên đồ thị.

<center><img src="img/fig1.png" alt="Ví dụ 1" width="180"></center>
<center><img src="img/fig2.png" alt="Ví dụ 2" width="180"></center>
<center><img src="img/fig3.png" alt="Ví dụ 3" width="180"></center>
