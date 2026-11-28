Bunnyland có những cánh đồng rộng lớn, nơi thỏ lùn Bunnyland (một loài thỏ bản địa) tự do chạy nhảy. Một cánh đồng như vậy có thể xem như một lưới ô vuông kích thước ~10^9 \times 10^9~. Các hàng được đánh số từ ~1~ đến ~10^9~ từ bắc xuống nam, các cột được đánh số từ ~1~ đến ~10^9~ từ tây sang đông. Ô ở hàng ~r~, cột ~c~ được gọi là ô ~(r, c)~.

Trên cánh đồng này có ~n~ con thỏ được đánh số từ ~1~ đến ~n~. Ban đầu, con thỏ thứ ~i~ ở ô ~(r_i, c_i)~. **Lúc đầu không có hai con thỏ nào ở cùng một ô**.

Khi bực mình, thỏ nhấc hai chân sau lên rồi đạp mạnh xuống đất, gọi là giậm chân. Bầy thỏ sẽ giậm chân tổng cộng ~m~ lần: vào đầu giây thứ ~j~, con thỏ ~t_j~ giậm chân. Mỗi khi một con thỏ giậm chân, tất cả các con thỏ còn lại sẽ di chuyển ra xa nó.

<center><img src="images/1_p6.png" alt="Hình" width="360"></center>

Cụ thể, khi thỏ A giậm chân, thỏ B di chuyển như sau:

- Nếu số hàng giữa A và B ít hơn số cột giữa A và B, B di chuyển ra xa A hai cột.
- Nếu số hàng giữa A và B bằng số cột giữa A và B, B di chuyển ra xa A một hàng và một cột.
- Nếu số hàng giữa A và B nhiều hơn số cột giữa A và B, B di chuyển ra xa A hai hàng.

Có thể chứng minh rằng sau mỗi lần giậm chân, các con thỏ vẫn ở các ô đôi một phân biệt.

Thỏ Benson vừa nghỉ hưu sau những năm nghiên cứu vi khuẩn độc hại và đến tìm đồng loại của mình, nhưng những cú giậm chân đã làm bầy thỏ chạy tán loạn. Hãy giúp Benson xác định vị trí cuối cùng của ~n~ con thỏ sau khi tất cả các lần giậm chân kết thúc.

**Dữ liệu đảm bảo không có con thỏ nào ra khỏi lưới trong suốt quá trình giậm chân.** Ngoài những lúc có thỏ giậm chân, các con thỏ không di chuyển.

## Input

Dòng đầu tiên chứa hai số nguyên ~n~ và ~m~ ~(1 \le n, m \le 5 \times 10^5)~.

~n~ dòng tiếp theo, dòng thứ ~i~ chứa hai số nguyên ~r_i~ và ~c_i~ ~(1 \le r_i, c_i \le 10^9)~. Các cặp ~(r_i, c_i)~ đôi một phân biệt.

Dòng cuối cùng chứa ~m~ số nguyên ~t_1, t_2, \ldots, t_m~ ~(1 \le t_j \le n)~.

## Output

In ra ~n~ dòng, dòng thứ ~i~ chứa hai số nguyên là hàng và cột của con thỏ thứ ~i~ sau khi tất cả các lần giậm chân kết thúc.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~18\%~ | ~n, m \le 2000~ |
| ~2~ | ~21\%~ | ~r_i = 1~ với mọi ~i~ |
| ~3~ | ~32\%~ | ~n \le 2000~ |
| ~4~ | ~13\%~ | ~n \le 10^5~ |
| ~5~ | ~16\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
2 1
1 1
2 2
1
```

## Sample Output 1

```
1 1
3 3
```

## Sample Input 2

```
13 1
7 7
3 7
4 4
4 10
5 6
6 4
6 8
8 7
8 10
9 3
9 5
9 9
10 6
1
```

## Sample Output 2

```
7 7
1 7
3 3
3 11
3 6
6 2
5 9
10 7
8 12
9 1
10 4
10 10
12 6
```

## Sample Input 3

```
3 2
1 10
1 20
1 30
1 3
```

## Sample Output 3

```
1 8
1 20
1 32
```

## Notes

Ở ví dụ ~1~, thỏ ~1~ ở ô ~(1, 1)~ và thỏ ~2~ ở ô ~(2, 2)~.

Vì số hàng giữa thỏ ~1~ và thỏ ~2~ bằng số cột giữa chúng, khi thỏ ~1~ giậm chân, thỏ ~2~ di chuyển ra xa thỏ ~1~ một hàng và một cột theo hướng đông nam, đến ô ~(3, 3)~. Thỏ ~1~ là con giậm chân nên vị trí của nó không thay đổi.

Ở ví dụ ~2~, hình vẽ ở phần đề bài chính là ví dụ này. Các mũi tên màu xanh cho biết các con thỏ khác di chuyển thế nào khi thỏ ~1~ ở ô ~(7, 7)~ giậm chân.
