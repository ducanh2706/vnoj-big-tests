Jakov là một người thầy nổi tiếng, rất thích dạy học và giúp đỡ những học sinh chăm chỉ. Năm học này, thầy quyết định dạy thêm tin học cho một nhóm học sinh thật sự khác thường. Cả ~n~ học sinh đều có những yêu cầu rất kì lạ, phải được đáp ứng thì mới chịu đến lớp học thêm, nhưng chuyện đó xin kể vào dịp khác.

Còn điều kiện để thầy Jakov mở buổi học thêm thì đơn giản hơn nhiều:

- Mọi học sinh tham gia buổi học thêm phải **có mặt ở trường từ đầu đến cuối** buổi học.
- Buổi học thêm phải có ít nhất ~k~ học sinh, nếu không thì sẽ không được tổ chức.

Nhờ thầy hiệu trưởng giúp, thầy Jakov đã biết lịch của cả ~n~ học sinh: học sinh thứ ~i~ có mặt ở trường từ mili giây thứ ~l_i~ đến hết mili giây thứ ~r_i - 1~ trong ngày.

Hãy giúp thầy Jakov trả lời câu hỏi: buổi học thêm có thể kéo dài tối đa bao lâu? Nếu thầy Jakov không thể tổ chức buổi học thêm nào, in ra ~0~.

## Input

Dòng đầu tiên chứa hai số nguyên dương ~n~ và ~k~ ~(1 \le n, k \le 3 \cdot 10^5)~.

Mỗi dòng trong ~n~ dòng tiếp theo chứa hai số nguyên ~l_i~ và ~r_i~ ~(1 \le l_i < r_i \le 86\,400\,000)~.

## Output

In ra một số duy nhất là thời lượng dài nhất của buổi học thêm mà thầy Jakov có thể tổ chức, hoặc ~0~ nếu không thể tổ chức.

## Scoring

- ~26~ test đầu tiên có ~k = 1~.
- ~26~ test tiếp theo có ~n \le 1000~ và ~k = 2~.
- ~26~ test tiếp theo có ~r_i \le 100~.
- ~26~ test còn lại không có ràng buộc gì thêm.

## Sample Input 1

```
5 1
1 3
1 4
1 5
1 6
1 7
```

## Sample Output 1

```
6
```

## Sample Input 2

```
5 2
6 10
8 14
5 9
5 6
4 6
```

## Sample Output 2

```
3
```

## Notes

Trong ví dụ thứ hai, buổi học thêm dài nhất mà thầy Jakov có thể tổ chức kéo dài ~3~ mili giây, vì học sinh thứ ~1~ và học sinh thứ ~3~ có thể cùng học trong các mili giây thứ ~6~, ~7~ và ~8~.
