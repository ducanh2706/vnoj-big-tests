Vito sống ở một thành phố có ~n~ công viên, được đánh số từ ~1~ đến ~n~. Các công viên được nối với nhau bằng ~n - 1~ con đường sao cho giữa hai công viên bất kì luôn có đường đi. Công viên thứ ~i~ có độ đẹp là ~v_i~.

Tối qua, Vito quyết định đi dạo quanh thành phố theo cách sau: mỗi khi đến một công viên, anh chọn ngẫu nhiên một con đường với xác suất như nhau rồi đi theo con đường đó sang công viên ở đầu bên kia. Nhưng trước khi xuất phát, nhìn qua cửa sổ tòa nhà cao tầng nơi mình ở, Vito thấy trên mỗi con đường đều có một con rắn, hoặc màu xanh hoặc màu đỏ. Rắn xanh tấn công mọi người đi từ công viên có số hiệu nhỏ hơn sang công viên có số hiệu lớn hơn, còn rắn đỏ tấn công mọi người đi theo chiều ngược lại. Vì không muốn bị rắn tấn công, Vito đổi kế hoạch: khi chọn ngẫu nhiên, anh chỉ xét những con đường mình có thể đi qua mà không bị rắn tấn công. Vito thích đi bộ đường dài nên chừng nào vẫn còn ít nhất một con đường an toàn để đi, anh sẽ không dừng lại.

Trong lúc đi cầu thang xuống, Vito quên sạch con đường nào có rắn xanh, con đường nào có rắn đỏ, nên anh tự hỏi: *nếu trên mỗi con đường, khả năng có rắn xanh và rắn đỏ là như nhau, thì độ đẹp kì vọng của chuyến đi bắt đầu từ công viên thứ ~i~ là bao nhiêu?*

Độ đẹp của một hành trình là tổng độ đẹp của các công viên được đi qua trong hành trình đó. Để tính độ đẹp kì vọng của chuyến đi, với mỗi hành trình có thể, ta lấy độ đẹp của hành trình đó nhân với xác suất Vito đi theo hành trình đó, rồi cộng tất cả lại.

## Input

Dòng đầu tiên chứa số nguyên ~n~ ~(2 \le n \le 10^6)~, số công viên.

Dòng thứ hai chứa ~n - 1~ số nguyên ~p_i~ ~(1 \le p_i < i)~: có một con đường nối công viên thứ ~i + 1~ với công viên thứ ~p_i~.

Dòng thứ ba chứa ~n~ số nguyên ~v_i~ ~(0 \le v_i \le 10^6)~, trong đó ~v_i~ là độ đẹp của công viên thứ ~i~.

## Output

Gọi độ đẹp kì vọng của chuyến đi bắt đầu từ công viên thứ ~i~ là ~\frac{a}{b}~ với ~a~, ~b~ là các số nguyên. Trên dòng thứ ~i~, in ra ~a \cdot b^{-1} \pmod{10^9 + 7}~, trong đó ~b^{-1}~ là nghịch đảo modulo ~10^9 + 7~ của ~b~.

## Scoring

- ~22~ test đầu tiên có ~n \le 10~.
- ~31~ test tiếp theo có ~n \le 1000~.
- ~25~ test tiếp theo có mỗi giá trị xuất hiện không quá ~2~ lần trong dãy ~p_i~.
- ~31~ test còn lại không có ràng buộc gì thêm.

Nếu ở một test, chương trình của bạn in đúng dòng đầu tiên nhưng sai ở các dòng sau, **bạn sẽ nhận được ~50\%~ số điểm của test đó.**

## Sample Input 1

```
2
1
2 1
```

## Sample Output 1

```
500000006
2
```

## Sample Input 2

```
3
1 1
8 8 8
```

## Sample Output 2

```
14
14
14
```

## Sample Input 3

```
11
1 1 1 2 3 4 1 2 6 2
1 1000 5 3 18 200 8 9 0 2 2
```

## Sample Output 3

```
968750272
610352580
450521029
536458466
199219275
662760680
190972315
90277951
824219264
941840425
532552597
```

## Notes

Trong ví dụ đầu tiên, độ đẹp kì vọng của chuyến đi bắt đầu từ công viên thứ nhất là

$$2.5 \equiv \frac{5}{2} \equiv 5 \cdot 2^{-1} \equiv 5 \cdot 500000004 \equiv 500000006 \pmod{10^9 + 7},$$

còn của chuyến đi bắt đầu từ công viên thứ hai là ~2~.

Trong ví dụ thứ hai, xác suất cả hai con rắn đều màu đỏ là ~\frac{1}{4}~, và khi đó nếu xuất phát từ công viên thứ nhất, Vito sẽ chọn ngẫu nhiên con đường để đi.
