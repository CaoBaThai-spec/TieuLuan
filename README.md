# Tiểu Luận: Phân Tích và Thiết Kế Thuật Toán — Đề Tài 8

> **Chủ đề:** Kiểm tra số nguyên tố — Giải thuật ngẫu nhiên *(Primality Testing — Randomized Algorithms)*
>
> **Chuyên đề thực hiện:** Thuật toán tất định — Chiến thuật vét cạn *(Deterministic Brute-Force Primality Testing)*

## 1. Thông tin chung

| Hạng mục | Chi tiết |
| :--- | :--- |
| **Học phần** | Phân tích và Thiết kế Thuật toán *(Design and Analysis of Algorithms)* |
| **Đề tài** | Đề tài 8: Kiểm tra số nguyên tố — Giải thuật ngẫu nhiên |
| **Sinh viên thực hiện** | Cao Bá Thái |
| **Mã số sinh viên (MSSV)** | `2551010206` |
| **Tài liệu nền tảng** | Rajeev Motwani & Prabhakar Raghavan (1995), *Randomized Algorithms*, Cambridge University Press (Chương 14 — Mục 14.6: *Primality Testing*, tr. 417–424) |
| **Ngôn ngữ & Công cụ** | C++17 (`g++ -O2`), Python 3 (`matplotlib`) |
| **Năm học** | 2026 |

## 2. Bối cảnh & Mục tiêu nghiên cứu

Theo giáo trình kinh điển *Randomized Algorithms* của Motwani & Raghavan (1995), kích thước thực sự của dữ liệu đầu vào đối với bài toán kiểm tra tính nguyên tố (`PRIMES`) trên số nguyên dương $n$ là độ dài biểu diễn nhị phân $b = \lfloor \log_2(n) \rfloor + 1$ bit. Một thuật toán chỉ được xem là chạy trong thời gian đa thức nếu số phép toán bit bị chặn trên bởi $O(b^k) = O((\log n)^k)$.

Kho mã nguồn này thực hiện nghiên cứu, chứng minh tính đúng đắn và đo lường thực nghiệm **Thuật toán tất định sử dụng chiến thuật vét cạn (Trial Division)** nhằm:

1. Xây dựng hệ quy chiếu chuẩn xác tuyệt đối ($100\%$ không sai số, kể cả trên các số giả nguyên tố **Carmichael**) làm mốc đối chứng *(baseline)* cho toàn bộ Đề tài 8.
2. Chỉ ra nút thắt cổ chai về độ phức tạp hàm mũ theo số bit đầu vào $O(2^{b/2})$ khi kích thước $n$ mở rộng, qua đó làm rõ động lực tất yếu dẫn đến sự ra đời của các **Giải thuật ngẫu nhiên** như *Solovay–Strassen* và *Miller–Rabin*.

## 3. Cấu trúc thư mục dự án

```text
TieuLuan/
├── .vscode/                          # Cấu hình biên dịch, chạy và debug trên VS Code
│   ├── launch.json
│   ├── settings.json
│   └── tasks.json
├── BaiTapThem/                       # Các thuật toán mở rộng & giải thuật ngẫu nhiên đối chiếu
│   ├── Count_Primes.cpp              # Bài toán đếm số lượng số nguyên tố
│   ├── Miller_Rabin.cpp              # Giải thuật kiểm tra số nguyên tố xác suất Miller–Rabin
│   └── Segmented_Sieve.cpp           # Sàng nguyên tố phân đoạn (Segmented Sieve)
├── code_index/                       # Mã nguồn thực nghiệm chính của chuyên đề Vét cạn
│   ├── primality_brute_force.cpp     # Cài đặt & đo hiệu năng 3 biến thể vét cạn (C++17)
│   ├── test_cases.txt                # Bộ 30 ca kiểm thử chuẩn hóa (biên, Carmichael, siêu lớn)
│   ├── expected_output.txt           # Kết quả kỳ vọng dùng để đối chiếu tự động (100% PASS)
│   ├── plot_benchmark.py             # Script Python trực quan hóa dữ liệu thực nghiệm
│   └── primality_benchmark_chart.png # Biểu đồ tăng trưởng thời gian & số phép chia modulo
├── .gitignore                        # Cấu hình loại trừ tệp thực thi (.exe) và tệp tạm
├── README.md                         # Tài liệu mô tả tổng quan và hướng dẫn sử dụng
└── Tieu_Luan_De_Tai.docx             # Báo cáo tiểu luận hoàn chỉnh
```

## 4. Cơ sở thuật toán & Phân tích độ phức tạp

Chương trình `code_index/primality_brute_force.cpp` cài đặt đồng thời 3 biến thể thuật toán tất định sử dụng kiểu số nguyên 64-bit (`long long`), áp dụng điều kiện chia nguyên `d <= n / d` thay cho `d * d <= n` để tránh hiện tượng tràn số nguyên *(integer overflow)* khi $n$ tiến tới ngưỡng $10^{18}$:

1. **Vét cạn thuần túy (`isPrimeNaive`):** Duyệt tuần tự toàn bộ không gian ước tiềm năng $d \in [2, n - 1]$.
2. **Vét cạn căn bậc hai (`isPrimeSqrt`):** Dựa trên định lý mọi hợp số $n > 1$ đều có ít nhất một ước nguyên tố $p \le \lfloor\sqrt{n}\rfloor$, thu hẹp miền duyệt xuống $[2, \lfloor\sqrt{n}\rfloor]$.
3. **Biến thể tối ưu bước nhảy $6k \pm 1$ (`isPrime6k`):** Loại bỏ toàn bộ bội số của $2$ và $3$, chỉ kiểm tra các ứng cử viên có dạng $6k - 1$ và $6k + 1$ (đóng vai trò mốc chuyển tiếp sang chuyên đề tối ưu bước nhảy).

### Bảng so sánh độ phức tạp lý thuyết

| Biến thể thuật toán | Best-Case ($n$ chẵn $> 2$) | Worst-Case (theo giá trị $n$) | Worst-Case (theo $b$ bit) | Số phép chia tối đa | Bộ nhớ phụ trợ |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **1. Vét cạn thuần túy** $[2 \dots n-1]$ | $\Theta(1)$ | $\Theta(n)$ | $\Theta(2^b)$ *(Hàm mũ)* | $n - 2$ | $O(1)$ |
| **2. Vét cạn căn bậc hai** $[2 \dots \lfloor\sqrt{n}\rfloor]$ | $\Theta(1)$ | $\Theta(\sqrt{n})$ | $\Theta(2^{b/2})$ *(Hàm mũ)* | $\lfloor\sqrt{n}\rfloor - 1$ | $O(1)$ |
| **3. Biến thể đối chiếu** $6k \pm 1$ $[5 \dots \lfloor\sqrt{n}\rfloor]$ | $\Theta(1)$ | $\Theta(\sqrt{n})$ | $\Theta(2^{b/2})$ *(Hàm mũ)* | $\approx \lfloor\sqrt{n}\rfloor / 3$ | $O(1)$ |

> **Lưu ý về chi phí bit:** Khi $n$ vượt quá thanh ghi phần cứng 64-bit, mỗi phép chia lấy dư trên số dài $b$ bit tiêu tốn $O(b^2)$ phép toán bit, nâng độ phức tạp bit thực tế của vét cạn căn bậc hai lên $O(b^2 \cdot 2^{b/2})$.

## 5. Thiết kế bộ kiểm thử (30 Test Cases)

Tệp `code_index/test_cases.txt` bao gồm **30 trường hợp kiểm thử** được phân thành 5 nhóm đặc thù nhằm bao phủ mọi kịch bản lý thuyết:

* **Nhóm 1 — Trường hợp biên (`EdgeCase`):** `n ∈ {-7, 0, 1, 2, 3}` (kiểm tra số âm, số $0$, số $1$, số nguyên tố chẵn duy nhất $2$ và số $3$).
* **Nhóm 2 — Hợp số chẵn & nhỏ (`EvenComposite`, `SmallComposite`):** `n ∈ {4, 15, 1000000}` (kiểm chứng kịch bản tốt nhất $\Theta(1)$).
* **Nhóm 3 — Số giả nguyên tố Carmichael (`Carmichael`):** `n ∈ {561, 1105, 1729, 2821, 6601, 8911, 41041}` (các hợp số thỏa mãn $a^{n-1} \equiv 1 \pmod n$ với mọi $\gcd(a, n) = 1$, vốn đánh lừa phép thử Fermat nhưng bị thuật toán tất định phát hiện chính xác $100\%$).
* **Nhóm 4 — Số nguyên tố tăng dần (7-bit đến 44-bit):** Từ `97` ($7$-bit) đến `10,000,000,000,037` ($44$-bit) để đo lường đường cong tăng trưởng thời gian thực thi.
* **Nhóm 5 — Hợp số bán nguyên tố cực đại (`SemiprimeWorstCase`):** `n = 1,000,000,007 × 1,000,000,009 = 1,000,000,016,000,000,063` ($60$-bit, $\approx 10^{18}$) — mô phỏng cấu trúc khóa RSA buộc thuật toán phải duyệt trọn miền căn bậc hai.

## 6. Kết quả thực nghiệm tiêu biểu

Chương trình đạt tỷ lệ chính xác **30/30 (100% PASS)**. Thời gian thực thi được đo bằng bộ đếm đơn điệu `std::chrono::steady_clock` (ngưỡng giới hạn cho bản vét cạn thuần túy $O(n)$ được đặt tại $n \le 2 \times 10^7$):

| Giá trị $n$ | Số bit ($b$) | Nhóm kiểm thử | Kết quả | Naive $O(n)$ ($\mu\text{s}$) | Sqrt $O(\sqrt{n})$ ($\mu\text{s}$ / phép chia) | Biến thể $6k \pm 1$ ($\mu\text{s}$ / phép chia) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| `-7` | 1 | `EdgeCase` | `COMPOSITE` | `0.001` | `0.001` *(0)* | `0.004` *(0)* |
| `2` | 2 | `EdgeCase` | `PRIME` | `0.001` | `0.003` *(0)* | `0.004` *(0)* |
| `561` | 10 | `Carmichael` | `COMPOSITE` | `0.003` | `0.004` *(2)* | `0.005` *(2)* |
| `41,041` | 16 | `Carmichael` | `COMPOSITE` | `0.013` | `0.013` *(6)* | `0.006` *(4)* |
| `1,000,000` | 20 | `EvenComposite` | `COMPOSITE` | `0.014` | `0.003` *(1)* | `0.004` *(1)* |
| `9,999,991` | 24 | `LargePrime` | `PRIME` | `25,226.398` | `7.985` *(3,161)* | `2.736` *(1,056)* |
| `1,000,000,007` | 30 | `VeryLargePrime` | `PRIME` | *Bỏ qua* | `80.145` *(31,621)* | `27.835` *(10,542)* |
| `10,000,000,000,037` | 44 | `UltraPrime` | `PRIME` | *Bỏ qua* | `7,545.409` *(3,162,276)* | `2,514.020` *(1,054,094)* |
| `1,000,000,016,000,000,063` | 60 | `SemiprimeWorstCase` | `COMPOSITE` | *Bỏ qua* | `2,479,295.446` *(1,000,000,006)* | `791,533.121` *(333,333,337)* |

### Trực quan hóa kết quả

![Biểu đồ tăng trưởng thời gian thực thi và số phép chia modulo](code_index/primality_benchmark_chart.png)

* **Biểu đồ A (Tăng trưởng thời gian thực thi — Log-Log):** Đường thực nghiệm của vét cạn căn bậc hai bám sát đường chuẩn lý thuyết $\Theta(\sqrt{n})$, trong khi vét cạn thuần túy có độ dốc gấp đôi và bùng nổ vượt ngưỡng đo từ $n > 2 \times 10^7$.
* **Biểu đồ B (Số phép chia modulo theo đặc trưng đầu vào):** Thể hiện rõ tính nhạy đầu vào của thuật toán (số chẵn $10^6$ chỉ tốn $1$ phép chia, số Carmichael $41,041$ tốn $6$ phép chia, trong khi bán nguyên tố $60$-bit tốn tới $1,000,000,006$ phép chia).

### Kết luận rút ra từ thực nghiệm

1. **Khớp với lý thuyết tiệm cận:** Trên đồ thị Log-Log, hệ số góc của vét cạn thuần túy gấp đôi vét cạn căn bậc hai ($n^1$ so với $n^{1/2}$), bám sát đường chuẩn $\Theta(\sqrt{n})$.
2. **Hiệu quả thu hẹp không gian tìm kiếm:** Tại mốc $n = 9,999,991$, vét cạn căn bậc hai nhanh hơn vét cạn thuần túy hơn **3,100 lần**, và tối ưu bước nhảy $6k \pm 1$ giảm tiếp chính xác **3 lần** số phép chia modulo.
3. **Cầu nối sang Giải thuật ngẫu nhiên:** Mỗi khi độ dài $n$ tăng thêm $20$ bit, thời gian chạy của vét cạn tăng gấp $1,000$ lần ($2^{10}$). Với số nguyên $60$-bit ($\approx 10^{18}$), thuật toán tốn gần $2.48\text{ giây}$ (hơn $1\text{ tỷ}$ phép chia). Ngoại suy cho khóa RSA $1024$-bit hoặc $2048$-bit, vét cạn hoàn toàn bất khả thi — khẳng định vai trò không thể thay thế của các giải thuật ngẫu nhiên (*Miller–Rabin*) trong mật mã học hiện đại.

## 7. Tài liệu tham khảo

1. Motwani, R., & Raghavan, P. (1995). *Randomized Algorithms*. Cambridge University Press. (Chương 14: *Number-Theoretic Algorithms*, Mục 14.6: *Primality Testing*, tr. 417–424).
2. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). MIT Press. (Chương 31, Mục 31.8: *Primality testing*).
3. Knuth, D. E. (1997). *The Art of Computer Programming, Volume 2: Seminumerical Algorithms* (3rd ed.). Addison-Wesley.
4. Agrawal, M., Kayal, N., & Saxena, N. (2004). *PRIMES is in P*. Annals of Mathematics, 160(2), 781–793.