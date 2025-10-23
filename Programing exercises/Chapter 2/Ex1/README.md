
-----


# Problem

## 2. Spatial Descriptions and Transformations

To make a friendly user interface, we wish to describe **orientations** in the planar world by a **single angle, $\theta$**, instead of by a $2 \times 2$ rotation matrix. The user will always communicate in terms of angle $\theta$, but internally we will need the rotation-matrix form.

For the **position-vector** part of a frame, the user will specify an $x$ and a $y$ value. So, we want to allow the user to specify a *frame* as a $3$-tuple: **$(x, y, \theta)$**. Internally, we wish to use a $2 \times 1$ position vector and a $2 \times 2$ rotation matrix. So, we need conversion routines.

Write a subroutine whose Pascal definition would begin:

```pascal
Procedure UTOI (VAR uform: vec3; VAR iform: frame);
````

where **UTOI** stands for "**U**ser form **TO** **I**nternal form." The first argument is the $3$-tuple **$(x, y, \theta)$**, and the second argument is of type **"frame,"** which consists of a ($2 \times 1$) position vector and a ($2 \times 2$) rotation matrix. If you wish, you may represent the frame with a ($3 \times 3$) homogeneous transform in which the third row is $\begin{bmatrix} 0 & 0 & 1 \end{bmatrix}$.

The inverse routine will also be necessary:

```pascal
Procedure ITOU (VAR iform: frame; VAR uform: vec3);
```



---
# Đề bài

## 2\. Mô tả và Chuyển đổi Không gian

Để tạo ra một giao diện người dùng thân thiện, chúng ta muốn mô tả các định hướng (orientations) trong mặt phẳng bằng một **góc đơn, $\theta$**, thay vì một ma trận quay $2 \times 2$. Người dùng sẽ luôn giao tiếp bằng góc $\theta$, nhưng nội bộ chúng ta sẽ cần dạng ma trận quay.

Đối với phần vector vị trí của một khung (frame), người dùng sẽ chỉ định giá trị $x$ và $y$. Vì vậy, chúng ta muốn cho phép người dùng chỉ định một *khung* dưới dạng một bộ ba: **$(x, y, \theta)$**. Nội bộ, chúng ta muốn sử dụng một vector vị trí $2 \times 1$ và một ma trận quay $2 \times 2$. Do đó, chúng ta cần các quy trình chuyển đổi.

Hãy viết một chương trình con mà định nghĩa Pascal của nó sẽ bắt đầu như sau:

```pascal
Procedure UTOI (VAR uform: vec3; VAR iform: frame);
```

trong đó **UTOI** là viết tắt của "**U**ser form **TO** **I**nternal form." Tham số đầu tiên là bộ ba $3$-tuple **$(x, y, \theta)$**, và tham số thứ hai có kiểu **"frame"**, bao gồm một vector vị trí ($2 \times 1$) và một ma trận quay ($2 \times 2$). Nếu muốn, bạn có thể biểu diễn khung bằng một phép biến đổi đồng nhất ($3 \times 3$) trong đó hàng thứ ba là $\begin{bmatrix} 0 & 0 & 1 \end{bmatrix}$.

Quy trình ngược lại cũng sẽ cần thiết:

```pascal
Procedure ITOU (VAR iform: frame; VAR uform: vec3);
```
