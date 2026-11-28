Mia vừa dành cả ngày ở một khu trượt tuyết khá lạ. Khu này gồm ~n~ trạm nghỉ, nối với nhau bằng các con dốc thành một cây có gốc tại trạm ~1~. Mỗi con dốc chỉ đi theo một chiều, từ trạm có số nhỏ hơn xuống trạm có số lớn hơn.

Cụ thể, với mỗi trạm ~i > 1~, ta biết trạm cha ~p_i~ ~(p_i < i)~ của nó trong cây. Từ đó xác định được mọi con dốc: con dốc ~i~ đi từ trạm ~p_i~ xuống trạm ~i~.

Trong ngày, Mia đã trượt qua mỗi con dốc đúng một lần và nhớ độ vui ~z_i~ cùng tốc độ ~b_i~ của từng con dốc.

Cuối ngày, Mia muốn trượt thêm một lần nữa. Vì đã rất mệt sau cả ngày trượt, cô sẽ chọn một đường trượt gồm không quá ~k~ con dốc liên tiếp, đi đúng theo chiều của các con dốc (từ trạm có số nhỏ hơn tới trạm có số lớn hơn). Trượt xong, một chiếc trực thăng sẽ đón cô về nhà.

Với mỗi đường trượt, gọi:

- ~z_{\text{first}}~ là độ vui của con dốc đầu tiên trên đường trượt
- ~z_{\text{last}}~ là độ vui của con dốc cuối cùng trên đường trượt
- ~b_i~ là tốc độ của các con dốc trên đường trượt

*Độ kịch tính* của đường trượt được tính bằng

$$z_{\text{last}} \cdot \left(z_{\text{last}} + \sum b_i\right) + z_{\text{first}}^2$$

Khi ~k = 1~, công thức vẫn giữ nguyên và ~\text{first} = \text{last}~.

Nhiệm vụ của bạn là tìm độ kịch tính lớn nhất của một đường trượt mà Mia có thể chọn.

## Input

Dòng đầu tiên chứa hai số nguyên dương ~n~ và ~k~ ~(1 \le k \le n \le 3 \cdot 10^5)~.

Dòng thứ hai chứa ~n - 1~ số nguyên ~p_2, p_3, \ldots, p_n~ ~(1 \le p_i < i)~, trong đó ~p_i~ là trạm cha của trạm ~i~.

Dòng thứ ba chứa ~n - 1~ số nguyên ~z_2, z_3, \ldots, z_n~ ~(1 \le z_i \le 10^5)~, là độ vui của các con dốc.

Dòng thứ tư chứa ~n - 1~ số nguyên ~b_2, b_3, \ldots, b_n~ ~(-10^5 \le b_i \le 10^5)~, là tốc độ của các con dốc.

## Output

In ra một số duy nhất là độ kịch tính lớn nhất của một đường trượt mà Mia có thể chọn.

## Scoring

- ~26~ test đầu tiên có ~n \le 1000~.
- ~26~ test tiếp theo có ~z_i = 1~ và ~b_i > 1~ với mọi con dốc ~i~.
- ~26~ test tiếp theo có ~n \le 50000~.
- ~26~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
5 1
1 2 2 1
5 4 8 7
6 3 9 3
```

## Sample Output 1

```
200
```

## Sample Input 2

```
9 2
1 2 1 1 4 3 6 5
1 3 7 8 4 1 8 2
1 -7 -1 -6 3 8 -1 6
```

## Sample Output 2

```
120
```

## Notes

Trong ví dụ đầu tiên, vì ~k = 1~ nên độ kịch tính lớn nhất của một đường trượt chính là độ kịch tính lớn nhất trong các con dốc đơn lẻ. Độ kịch tính của các con dốc lần lượt là ~80~, ~44~, ~200~ và ~119~, nên đáp án là ~200~.
