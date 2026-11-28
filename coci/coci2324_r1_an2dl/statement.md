Trong lúc đi dạo quanh Tòa nhà 21, bạn bắt gặp một bức tường phủ kín các con số, được xếp thành một bảng gồm ~n~ hàng và ~m~ cột. Bạn để ý thấy có một cái khung dựng sát tường, vừa đủ lớn để bao trọn ~r~ hàng và ~s~ cột của bảng trên tường. Cạnh cái khung còn có một cây bút chì và một tờ giấy kẻ sẵn một bảng trống.

Bảng trên tờ giấy trống trơn khiến bạn thấy buồn, nên bạn quyết định nghịch cái khung để điền vào bảng.

Bạn áp khung lên tường sao cho số ở hàng ~i~, cột ~j~ nằm ở góc trên bên trái của khung và các cạnh của khung song song với các cạnh của bức tường. Vì thích số lớn, bạn lấy số lớn nhất trong khung rồi viết vào ô ở hàng ~i~, cột ~j~ của bảng trên tờ giấy.

Bạn làm như vậy với mọi vị trí có thể đặt khung trên tường (khung phải nằm trọn trong bức tường và bên trong có đúng ~r \times s~ số), lần nào các cạnh của khung cũng song song với các cạnh của bức tường.

Làm xong, bạn thấy bảng trên tờ giấy còn đẹp hơn cả bảng trên tường. Hỏi bảng trên tờ giấy chứa những số nào?

## Input

Dòng đầu tiên chứa hai số nguyên ~n~ và ~m~ ~(1 \le n, m \le 4000)~, số hàng và số cột của bảng trên tường.

~n~ dòng tiếp theo, mỗi dòng chứa ~m~ số nguyên ~a_{i,j}~ ~(|a_{i,j}| \le 10000)~, trong đó ~a_{i,j}~ là số ở hàng ~i~, cột ~j~ của bảng trên tường.

Dòng cuối cùng chứa hai số nguyên ~r~ và ~s~ ~(1 \le r \le n, 1 \le s \le m)~, kích thước của khung.

## Output

In ra các số trong bảng trên tờ giấy.

## Scoring

- ~5~ test đầu tiên có ~n, m \le 40~, ~r = n~ và ~s = m~.
- ~5~ test tiếp theo có ~n, m \le 40~.
- ~7~ test tiếp theo có ~n, m \le 1000~.
- ~7~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
3 3
1 1 2
2 3 4
4 3 2
3 3
```

## Sample Output 1

```
4 
```

## Sample Input 2

```
3 3
1 1 2
2 3 4
4 3 2
2 1
```

## Sample Output 2

```
2 3 4 
4 3 4 
```

## Sample Input 3

```
5 5
-1 -3 -4 -2 4
-8 -7 -9 -10 11
5 2 -8 -2 1
13 -3 -2 -6 -9
11 6 2 7 4
2 3
```

## Sample Output 3

```
-1 -2 11 
5 2 11 
13 2 1 
13 7 7 
```

## Notes

Trong ví dụ đầu tiên, khung đủ lớn để chứa cả bảng trên tường. Số lớn nhất trong khung là ~4~, nên đó là số duy nhất được viết vào bảng trên tờ giấy.

Trong ví dụ thứ hai, hình dưới đây cho thấy mọi vị trí có thể đặt khung. Số lớn nhất ứng với mỗi vị trí được viết bằng màu đỏ.

<center><img src="img/fig1.png" alt="Ví dụ 2" width="576"></center>
