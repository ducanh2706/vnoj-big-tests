Chính quyền thành phố quyết định xây thêm công viên để làm đẹp cảnh quan. Để công viên không chỉ đẹp mà còn có ích, họ phải chọn kỹ những khu dân cư sẽ có công viên, sao cho trẻ em ở các khu khác đều có ít nhất một công viên ở gần.

Thành phố có ~n~ khu dân cư, được nối với nhau bởi ~n - 1~ con đường, mỗi con đường có một độ dài nhất định. Các khu dân cư và các con đường tạo thành một cây. Thành phố cần xây đúng ~k~ công viên ở ~k~ khu dân cư khác nhau sao cho các khu còn lại ở càng gần công viên càng tốt. Cụ thể, chính quyền muốn khoảng cách lớn nhất từ một khu dân cư đến công viên gần nó nhất là nhỏ nhất có thể.

Hãy giúp chính quyền thành phố xác định những khu dân cư cần xây công viên, đồng thời tính khoảng cách lớn nhất đó.

## Input

Dòng đầu tiên chứa hai số nguyên dương ~n~ và ~k~ ~(1 \leq k \leq n \leq 200\,000)~, số khu dân cư và số công viên.

Dòng thứ ~i~ trong ~n - 1~ dòng tiếp theo chứa ba số nguyên dương ~a_i~, ~b_i~ và ~w_i~ ~(1 \leq a_i, b_i \leq n, 1 \leq w_i \leq 10^9)~: khu dân cư ~a_i~ và khu dân cư ~b_i~ được nối với nhau bởi một con đường có độ dài ~w_i~.

## Output

Dòng đầu tiên in ra giá trị nhỏ nhất có thể của khoảng cách lớn nhất nêu trên.

Dòng thứ hai in ra ~k~ số nguyên dương là chỉ số các khu dân cư được xây công viên. Nếu có nhiều đáp án, in ra bất kì.

## Scoring

- ~14~ test đầu tiên có ~1 \leq n \leq 20~.
- ~17~ test tiếp theo có ~k = 1~.
- ~21~ test tiếp theo có ~a_i = i, b_i = i + 1~ với mọi ~i~.
- ~26~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
9 3
1 2 5
1 3 1
3 4 10
3 5 9
5 6 8
2 7 1
2 8 2
8 9 7
```

## Sample Output 1

```
8
4 5 8
```

## Sample Input 2

```
5 2
1 2 3
2 3 7
3 4 3
4 5 3
```

## Sample Output 2

```
3
2 4
```

## Sample Input 3

```
7 4
1 3 1
1 4 1
2 3 1
5 3 1
4 7 1
4 6 1
```

## Sample Output 3

```
1
3 4 1 2
```

## Notes

Trong ví dụ thứ ba, nếu chỉ xây công viên ở khu ~3~ và khu ~4~ thì khoảng cách lớn nhất vẫn không đổi, nhưng chính quyền muốn xây đúng ~k~ công viên nên cần xây thêm hai công viên ở nơi khác.
