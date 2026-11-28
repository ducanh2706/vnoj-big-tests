Patrik được tặng một cây gồm ~n~ đỉnh và quyết định tô màu các cạnh của cây bằng ~k~ màu khác nhau.

Ban đầu, mọi cạnh của cây đều có màu ~0~. Patrik lần lượt dùng từng màu theo thứ tự từ ~1~ đến ~k~: với màu thứ ~i~, cậu tô tất cả các cạnh trên đường đi ngắn nhất từ đỉnh ~x_i~ đến đỉnh ~y_i~. Nếu một cạnh trên đường đi đó đã được tô từ trước thì màu mới sẽ đè lên màu cũ.

Hãy giúp Patrik xác định màu cuối cùng của từng cạnh.

## Input

Dòng đầu tiên chứa hai số nguyên ~n~ và ~k~ ~(2 \leq n \leq 10^6, 1 \leq k \leq 10^6)~, số đỉnh của cây và số màu.

~n - 1~ dòng tiếp theo, dòng thứ ~i~ chứa hai số nguyên ~u_i~ và ~v_i~ ~(1 \leq u_i, v_i \leq n)~: cạnh thứ ~i~ nối hai đỉnh ~u_i~ và ~v_i~. Dữ liệu đảm bảo các cạnh tạo thành một cây.

~k~ dòng tiếp theo, dòng thứ ~i~ chứa hai số nguyên ~x_i~ và ~y_i~ ~(1 \leq x_i, y_i \leq n)~: Patrik dùng màu thứ ~i~ để tô các cạnh trên đường đi giữa hai đỉnh này.

## Output

In ra trên một dòng màu cuối cùng của từng cạnh, theo thứ tự các cạnh được cho trong input.

## Scoring

- ~23~ test đầu tiên có ~u_i = i~ và ~v_i = i + 1~ với mọi ~i~.
- ~26~ test tiếp theo có ~n, k \leq 2000~.
- ~26~ test tiếp theo có ~n \leq 10^5~.
- ~26~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
6 2
1 2
2 3
2 4
1 5
4 6
5 2
6 1
```

## Sample Output 1

```
2 0 2 1 2
```

## Sample Input 2

```
5 4
1 2
2 3
3 4
4 5
5 5
4 3
2 1
2 4
```

## Sample Output 2

```
3 4 4 0
```

## Sample Input 3

```
5 4
3 5
2 3
4 3
5 1
4 1
5 5
4 2
1 5
```

## Sample Output 3

```
1 3 3 4
```

## Notes

Trong ví dụ đầu tiên, Patrik tô các cạnh ~1~ và ~4~ bằng màu thứ nhất, sau đó tô các cạnh ~1~, ~3~ và ~5~ bằng màu thứ hai.
