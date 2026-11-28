Rùa Syrup sống trong một thị trấn gồm ~N~ địa điểm và ~M~ con đường. Các địa điểm được đánh số từ ~1~ đến ~N~, các con đường được đánh số từ ~1~ đến ~M~. Con đường thứ ~i~ nối trực tiếp hai địa điểm ~A_i~ và ~B_i~, có độ dài ~W_i~ và đi được theo cả hai chiều. Từ một địa điểm bất kì luôn có thể đi đến mọi địa điểm khác, và không có hai con đường nào nối cùng một cặp địa điểm.

Mỗi con đường có phong cảnh riêng, và người dân thị trấn từ lâu đã thống nhất với nhau con đường nào đẹp hơn con đường nào. Số hiệu hiện nay của các con đường phản ánh đúng điều đó: con đường có số hiệu càng lớn thì càng đẹp.

Gần đây, người dân muốn thị trấn đẹp hơn nữa. Sau khi cân nhắc nhiều yếu tố về công năng lẫn thẩm mỹ, họ đi đến một phương án: chọn hai con đường bất kì, rồi xây một bản sao của con đường đẹp hơn nối vào con đường còn lại, làm con đường đó dài thêm đúng bằng độ dài của con đường đẹp hơn. Nói cách khác, có thể sao chép con đường ~j~ vào con đường ~i~ khi và chỉ khi ~i < j~, và khi đó độ dài con đường ~i~ trở thành ~W_i + W_j~. Việc còn lại chỉ là bỏ phiếu chọn ra một cặp con đường để thực hiện dự án.

Syrup thường xuyên đi lại giữa nhà mình ở địa điểm ~N~ và quảng trường chính ở địa điểm ~1~. Syrup muốn biết trước khoảng cách ngắn nhất giữa hai địa điểm này có thể lớn đến mức nào sau khi dự án hoàn thành. Nhiệm vụ của bạn là tìm giá trị đó.

## Input

Dòng đầu tiên chứa hai số nguyên ~N~ và ~M~ ~(3 \le N \le 3 \times 10^5, 2 \le M \le 3 \times 10^5)~.

~M~ dòng tiếp theo, dòng thứ ~i~ chứa ba số nguyên ~A_i~, ~B_i~ và ~W_i~ ~(1 \le A_i \ne B_i \le N, 0 \le W_i \le 10^9)~, mô tả con đường thứ ~i~.

## Output

In ra một số nguyên là độ dài lớn nhất có thể của đường đi ngắn nhất giữa địa điểm ~1~ và địa điểm ~N~ sau khi thực hiện dự án.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~5\%~ | ~N, M \le 100~ |
| ~2~ | ~8\%~ | ~N, M \le 2000~ |
| ~3~ | ~7\%~ | ~M = N - 1~ |
| ~4~ | ~15\%~ | ~M = N~ |
| ~5~ | ~16\%~ | ~W_i = 1~ |
| ~6~ | ~22\%~ | ~0 \le W_i \le 10~ |
| ~7~ | ~27\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
6 8
5 6 2
3 1 4
1 2 2
6 2 3
5 3 3
3 2 1
4 6 3
2 4 2
```

## Sample Output 1

```
8
```

## Sample Input 2

```
5 6
1 2 1
4 3 1
2 4 1
3 2 1
1 3 1
4 5 1
```

## Sample Output 2

```
3
```

## Sample Input 3

```
7 6
2 1 4
1 3 3
4 5 4
5 7 3
4 6 2
1 4 0
```

## Sample Output 3

```
10
```

## Sample Input 4

```
5 5
4 3 3
1 4 4
3 1 3
4 5 2
2 3 1
```

## Sample Output 4

```
8
```

## Notes

Ở ví dụ ~1~, thị trấn được vẽ như hình dưới đây.

<center><img src="images/v1_p3.png" alt="Hình" width="490"></center>

Ban đầu, đường đi ngắn nhất giữa địa điểm ~1~ và địa điểm ~6~ là ~1 \to 2 \to 6~, có độ dài ~5~. Nếu con đường ~3~ (màu xanh dương) được nối thêm bản sao của một con đường đẹp hơn bất kì có độ dài ~3~, đường đi ngắn nhất có thể dài tới ~8~ (các con đường màu đỏ).

Ở ví dụ ~2~, thị trấn được vẽ như hình dưới đây.

<center><img src="images/v2_p4.png" alt="Hình" width="532"></center>

Có thể chứng minh rằng dù nối con đường đẹp hơn nào vào con đường kém đẹp hơn nào, đường đi ngắn nhất cũng không dài hơn giá trị ban đầu là ~3~.

Ở ví dụ ~3~, thị trấn được vẽ như hình dưới đây.

<center><img src="images/v3_p5.png" alt="Hình" width="527"></center>

Ở ví dụ ~4~, thị trấn được vẽ như hình dưới đây.

<center><img src="images/v4_p5.png" alt="Hình" width="364"></center>
