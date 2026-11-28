Với mong muốn trở thành người giỏi nhất, bạn lên đường đi khắp vùng để chứng tỏ sức mạnh bằng cách thu thập huy hiệu của các nhà thi đấu. Bạn bắt đầu chuyến phiêu lưu một mình, mang theo chú Pokemon đầu tiên và duy nhất của mình, một chú *Wabbit* huyền thoại.

Wabbit bắt đầu ở cấp ~0~ và **chỉ có thể** lên cấp bằng cách thách đấu các nhà thi đấu. Có ~N~ nhà thi đấu nằm rải rác khắp vùng, được đánh số từ ~1~ đến ~N~, và bạn có thể thách đấu chúng theo thứ tự bất kì. Để tránh việc cày cấp quá đà, nhà thi đấu thứ ~i~ có giới hạn cấp ~L_i~: bạn chỉ được thách đấu nhà thi đấu này nếu cấp hiện tại của Wabbit **nhỏ hơn hoặc bằng ~L_i~**.

Số huấn luyện viên phải đánh bại ở mỗi nhà thi đấu có thể khác nhau, nên số cấp Wabbit nhận được sau mỗi lần thách đấu cũng có thể khác nhau. Cụ thể, sau khi thách đấu nhà thi đấu thứ ~i~, Wabbit tăng thêm ~X_i~ cấp.

Nhà thi đấu thứ ~i~ trao cho người thách đấu thành công huy hiệu ~i~ của riêng mình. Hãy tìm số huy hiệu khác nhau nhiều nhất mà bạn có thể nhận được nếu thách đấu các nhà thi đấu một cách tối ưu.

## Input

Dòng đầu tiên chứa một số nguyên ~N~ ~(1 \le N \le 5 \times 10^5)~, số nhà thi đấu.

Dòng thứ hai chứa ~N~ số nguyên ~X_1, X_2, \ldots, X_N~ ~(1 \le X_i \le 10^9)~, trong đó ~X_i~ là số cấp Wabbit nhận được khi thách đấu nhà thi đấu thứ ~i~.

Dòng thứ ba chứa ~N~ số nguyên ~L_1, L_2, \ldots, L_N~ ~(1 \le L_i \le 10^9)~, trong đó ~L_i~ là giới hạn cấp của nhà thi đấu thứ ~i~.

## Output

In ra một số nguyên là số huy hiệu khác nhau nhiều nhất có thể nhận được.

## Scoring

| Subtask | Điểm | Giới hạn |
|:-:|:-:|---|
| ~1~ | ~15\%~ | ~1 \le N \le 10~ |
| ~2~ | ~9\%~ | Mọi ~L_i~ bằng nhau |
| ~3~ | ~27\%~ | ~1 \le N \le 5000~ |
| ~4~ | ~49\%~ | Không có giới hạn gì thêm |

## Sample Input 1

```
5
4 6 3 5 2
10 6 4 8 12
```

## Sample Output 1

```
4
```

## Sample Input 2

```
5
3 9 4 2 6
10 10 10 10 10
```

## Sample Output 2

```
4
```

## Notes

Ở ví dụ ~1~, một cách tối ưu là thách đấu các nhà thi đấu theo thứ tự ~3, 4, 1, 5~.

Ở ví dụ ~2~, một cách tối ưu là thách đấu các nhà thi đấu theo thứ tự ~1, 3, 4, 2~.

Sau khi thách đấu nhà thi đấu ~4~, Wabbit ở cấp ~9~, vẫn nằm trong giới hạn cấp của nhà thi đấu ~2~ nên có thể thách đấu nó.

Cuối cùng Wabbit ở cấp ~18~, vượt quá giới hạn cấp của nhà thi đấu ~5~ nên không thể thách đấu nó nữa.
