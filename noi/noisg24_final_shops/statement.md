James là thị trưởng của Yuland, vùng đất gồm ~n~ thành phố được nối với nhau bởi ~m~ con đường hai chiều. Từ một thành phố bất kỳ có thể đi đến mọi thành phố khác chỉ bằng các con đường này. Lưu ý rằng giữa hai thành phố có thể có nhiều con đường.

Mỗi thành phố có thể có một cửa hàng thỏ hoặc một cửa hàng vịt, nhưng không thể có cả hai. Người dân ở thành phố nào cũng muốn sưu tầm **cả hai** loài vật. Độ bất tiện của một thành phố là giá trị lớn hơn giữa khoảng cách đến cửa hàng thỏ gần nhất và khoảng cách đến cửa hàng vịt gần nhất.

James chưa xây cửa hàng nào và cần bạn giúp chọn loại cửa hàng để xây ở từng thành phố, sao cho độ bất tiện lớn nhất trong tất cả các thành phố là **nhỏ nhất**.

## Input

Dòng đầu tiên chứa hai số nguyên ~n~ và ~m~ ~(2 \le n, m \le 5 \times 10^5)~.

~m~ dòng tiếp theo, dòng thứ ~i~ chứa ba số nguyên ~u_i~, ~v_i~ và ~w_i~ ~(1 \le u_i, v_i \le n, 1 \le w_i \le 10^9)~: có một con đường độ dài ~w_i~ nối thành phố ~u_i~ và thành phố ~v_i~.

## Output

Dòng đầu tiên in ra giá trị nhỏ nhất có thể của độ bất tiện lớn nhất trong tất cả các thành phố.

Dòng thứ hai in ra một xâu gồm ~n~ ký tự, mỗi ký tự là `B` hoặc `D`. Ký tự thứ ~i~ là `B` nếu bạn xây cửa hàng thỏ ở thành phố thứ ~i~, và là `D` nếu bạn xây cửa hàng vịt ở đó. Nếu có nhiều cách xây mà độ bất tiện lớn nhất bằng số ở dòng đầu tiên, in ra cách bất kỳ.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~7\%~ | ~n \le 16~ |
| ~2~ | ~13\%~ | ~m = n - 1~, ~u_i = i~, ~v_i = i + 1~ |
| ~3~ | ~18\%~ | ~m = n - 1~ |
| ~4~ | ~24\%~ | ~w_i = 1~ |
| ~5~ | ~38\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
3 3
1 2 3
2 3 1
1 3 2
```

## Sample Output 1

```
2
BBD
```

## Sample Input 2

```
5 6
3 2 3
4 2 1
5 3 9
1 3 5
1 4 2
2 3 1
```

## Sample Output 2

```
9
BBDDB
```

## Notes

Ở ví dụ ~1~, thành phố ~1~ và ~2~ có cửa hàng thỏ, còn thành phố ~3~ có cửa hàng vịt. Khi đó độ bất tiện của các thành phố lần lượt là ~2, 1, 1~, lớn nhất là ~2~ ở thành phố ~1~.

Ở ví dụ ~2~, nếu xây theo cách `DBDDB` thì độ bất tiện của các thành phố lần lượt là ~3, 1, 1, 1, 9~, lớn nhất là ~9~ ở thành phố ~5~. Cách xây `BBDDB` trong output mẫu ở trên cũng cho độ bất tiện lớn nhất là ~9~.
