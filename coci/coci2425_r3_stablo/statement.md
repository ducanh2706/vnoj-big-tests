Toni quyết định ra một bài cho HONI (và COCI). Vốn không ưa trẻ con, anh muốn bài càng khó càng tốt. Thế là anh nghĩ ra một bài toán phức tạp về một cái cây liên tục thay đổi, chỉ để thí sinh khổ sở hết mức có thể.

Cho một cây không trọng số gồm ~N~ đỉnh, gốc là đỉnh ~1~. Mỗi đỉnh ~i~ có một giá trị ~v_i~. Cấu trúc cây được cho bởi dãy ~p~: với mỗi ~i~ từ ~1~ đến ~N - 1~, ~p_i~ là cha của đỉnh ~i + 1~.

Với mỗi đỉnh ~y~ của cây, hàm ~f(y)~ được định nghĩa như sau:

$$f(y) = \sum_{x \in S_y} d(x, y) \cdot v_x$$

trong đó ~d(x, y)~ là khoảng cách giữa hai đỉnh ~x~ và ~y~, còn ~S_y~ là tập các đỉnh nhận ~y~ làm tổ tiên.

Có ~Q~ truy vấn, mỗi truy vấn gồm hai đỉnh ~x~ và ~y~. Với mỗi truy vấn, cần mô phỏng phép biến đổi sau trên cây rồi tính ~f(y)~:

1. Nối tất cả các con của ~x~ vào cha của ~x~.
2. Xóa ~x~ khỏi cây.
3. Chèn lại đỉnh ~x~ vào cây, nằm giữa ~y~ và đỉnh con của ~y~ có cây con chứa ~x~ trước khi xóa.

Nếu ~y~ là cha của ~x~ thì cây giữ nguyên. Dữ liệu đảm bảo ~x~ luôn nằm trong cây con của ~y~. Các thay đổi trên cây chỉ là tạm thời: sau mỗi truy vấn, cây trở lại trạng thái ban đầu.

## Input

Dòng đầu tiên chứa hai số nguyên ~N~ và ~Q~ ~(1 \le N, Q \le 5 \cdot 10^5)~, số đỉnh của cây và số truy vấn.

Dòng thứ hai chứa ~N~ số nguyên ~v_i~ ~(1 \le v_i \le 10^6)~, giá trị của các đỉnh.

Dòng thứ ba chứa ~N - 1~ số nguyên ~p_i~ ~(1 \le p_i \le i)~, trong đó ~p_i~ là cha của đỉnh ~i + 1~.

~Q~ dòng tiếp theo, mỗi dòng chứa hai số nguyên ~x~ và ~y~ ~(1 \le x, y \le N)~ mô tả một truy vấn.

## Output

In ra ~Q~ dòng, dòng thứ ~i~ là giá trị ~f(y)~ trên cây sau khi biến đổi ở truy vấn thứ ~i~.

## Scoring

- ~17~ test đầu tiên có ~N, Q \le 1000~.
- ~15~ test tiếp theo có cây dạng đường thẳng: ~p_i = i~ với mọi ~i~.
- ~16~ test tiếp theo thỏa mãn mỗi đỉnh có không quá ~20~ con.
- ~20~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
3 1
1 2 3
1 2
3 1
```

## Sample Output 1

```
7
```

## Sample Input 2

```
3 2
4 5 6
1 1
2 1
3 1
```

## Sample Output 2

```
11
11
```

## Sample Input 3

```
5 3
2 5 2 2 2
1 2 3 2
4 3
3 2
5 1
```

## Sample Output 3

```
2
8
26
```

## Notes

Trong ví dụ đầu tiên, sau khi biến đổi, đỉnh ~3~ cách đỉnh ~1~ một khoảng ~1~, còn đỉnh ~2~ cách đỉnh ~1~ một khoảng ~2~. Kết quả là ~3 + 2 \cdot 2 = 7~.
