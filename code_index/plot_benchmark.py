"""
De tai 8: Kiem tra so nguyen to - Giai thuat ngau nhien
Phan thuc hien: Thuat toan tat dinh - Chien thuat vet can (Deterministic Brute Force)
Script Python ve do thi phan tich hieu nang thuc nghiem tu file benchmark_results.csv

Yeu cau thu vien: matplotlib, pandas (hoac csv chuan)
Chay: python plot_benchmark.py
"""

import csv
import math
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

def load_results(csv_file="benchmark_results.csv"):
    rows = []
    with open(csv_file, "r", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append({
                "n": int(r["n"]),
                "bit_length": int(r["bit_length"]),
                "category": r["category"],
                "is_prime": int(r["is_prime"]),
                "naive_time_us": float(r["naive_time_us"]),
                "naive_ops": int(r["naive_ops"]),
                "sqrt_time_us": float(r["sqrt_time_us"]),
                "sqrt_ops": int(r["sqrt_ops"]),
                "opt6k_time_us": float(r["opt6k_time_us"]),
                "opt6k_ops": int(r["opt6k_ops"]),
                "status": r["status"]
            })
    return rows

def plot_charts(rows, output_img="primality_benchmark_chart.png"):
    plt.rcParams["font.sans-serif"] = "DejaVu Sans"
    plt.rcParams["axes.edgecolor"] = "#333333"
    plt.rcParams["axes.linewidth"] = 0.8

    # Loc cac truong hop xau nhat (so nguyen to hoac semiprime) de thay ro do phuc tap ly thuyet
    worst_cases = sorted(
        [r for r in rows if r["is_prime"] == 1 or r["category"] == "SemiprimeWorstCase"],
        key=lambda x: x["n"]
    )

    naive_wc = [r for r in worst_cases if r["naive_time_us"] > 0]
    sqrt_wc = [r for r in worst_cases if r["sqrt_time_us"] > 0]

    fig, axes = plt.subplots(1, 2, figsize=(14, 5.8), dpi=300)
    fig.patch.set_facecolor("white")

    # --- BIEU DO 1: SO SANH THOI GIAN CHAY TREN THANG LOG-LOG (WORST-CASE) ---
    ax1 = axes[0]
    ax1.set_xscale("log")
    ax1.set_yscale("log")

    ax1.plot(
        [r["n"] for r in naive_wc],
        [r["naive_time_us"] for r in naive_wc],
        marker="o", markersize=6, linewidth=2.0, color="#C0392B",
        label="Vét cạn thuần túy O(n) [2 .. n-1]"
    )
    ax1.plot(
        [r["n"] for r in sqrt_wc],
        [r["sqrt_time_us"] for r in sqrt_wc],
        marker="s", markersize=6, linewidth=2.0, color="#1F618D",
        label="Vét cạn căn bậc hai O(√n) [2 .. √n]"
    )
    ax1.plot(
        [r["n"] for r in sqrt_wc],
        [r["opt6k_time_us"] for r in sqrt_wc],
        marker="^", markersize=6, linewidth=2.0, color="#117A65",
        label="Vét cạn tối ưu bước nhảy 6k ± 1 O(√n)"
    )

    # Duong tham chieu ly thuyet c * sqrt(n)
    if len(sqrt_wc) >= 3:
        ref_idx = len(sqrt_wc) // 2
        c_scale = sqrt_wc[ref_idx]["sqrt_time_us"] / math.sqrt(sqrt_wc[ref_idx]["n"])
        x_ref = [r["n"] for r in sqrt_wc]
        y_ref = [c_scale * math.sqrt(x) for x in x_ref]
        ax1.plot(
            x_ref, y_ref, linestyle="--", linewidth=1.3, color="#7F8C8D",
            label="Đường chuẩn lý thuyết Θ(√n)"
        )

    ax1.set_title("A. Tăng trưởng thời gian thực thi (Worst-Case, Log-Log)", fontsize=11.5, fontweight="bold", pad=10)
    ax1.set_xlabel("Giá trị đầu vào n (thang logarit)", fontsize=10)
    ax1.set_ylabel("Thời gian thực thi trung bình (micro giây - µs)", fontsize=10)
    ax1.grid(True, which="major", linestyle="-", alpha=0.35, color="#BDC3C7")
    ax1.grid(True, which="minor", linestyle=":", alpha=0.2, color="#BDC3C7")
    ax1.legend(loc="upper left", fontsize=8.5, frameon=True, facecolor="#FAFAFA")

    # --- BIEU DO 2: SO SANH SO PHEP CHIA THEO NHOM DAU VAO (INPUT SENSITIVITY) ---
    ax2 = axes[1]
    selected_labels = [
        ("10^6 (Chẵn)", 1000000),
        ("41,041\n(Carmichael)", 41041),
        ("9,999,991\n(Prime 10^7)", 9999991),
        ("10^9 + 7\n(Prime 10^9)", 1000000007),
        ("10^13 + 37\n(Prime 10^13)", 10000000000037),
        ("p*q ~ 10^18\n(Semiprime)", 1000000016000000063)
    ]

    row_map = {r["n"]: r for r in rows}
    labels, ops_sqrt_vals, ops_6k_vals = [], [], []
    for lbl, val in selected_labels:
        if val in row_map:
            labels.append(lbl)
            ops_sqrt_vals.append(max(1, row_map[val]["sqrt_ops"]))
            ops_6k_vals.append(max(1, row_map[val]["opt6k_ops"]))

    x_pos = range(len(labels))
    width = 0.36

    bars1 = ax2.bar([i - width/2 for i in x_pos], ops_sqrt_vals, width=width, color="#2980B9", label="Vét cạn căn bậc hai [2..√n]")
    bars2 = ax2.bar([i + width/2 for i in x_pos], ops_6k_vals, width=width, color="#16A085", label="Vét cạn tối ưu 6k ± 1")

    ax2.set_yscale("log")
    ax2.set_ylim(0.5, 6e9)
    ax2.set_xticks(list(x_pos))
    ax2.set_xticklabels(labels, fontsize=8.5)
    ax2.set_title("B. Số phép chia thực hiện theo đặc trưng đầu vào", fontsize=11.5, fontweight="bold", pad=10)
    ax2.set_ylabel("Số phép chia modulo (thang logarit)", fontsize=10)
    ax2.grid(True, axis="y", which="major", linestyle="-", alpha=0.35, color="#BDC3C7")
    ax2.legend(loc="upper left", fontsize=8.5, frameon=True, facecolor="#FAFAFA")

    for bar in bars1:
        h = bar.get_height()
        ax2.annotate(f"{int(h):,}",
                     xy=(bar.get_x() + bar.get_width()/2, h),
                     xytext=(0, 3), textcoords="offset points",
                     ha="center", va="bottom", fontsize=7, rotation=0, color="#1B4F72")

    plt.suptitle(
        "Đánh giá Thực nghiệm Thuật toán Tất định Vét cạn Kiểm tra Số nguyên tố (Đề tài 8)",
        fontsize=13, fontweight="bold", y=0.98
    )
    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(output_img, dpi=300)
    print(f"Da luu bieu do thanh cong tai: {output_img}")

if __name__ == "__main__":
    data = load_results("benchmark_results.csv")
    plot_charts(data, "primality_benchmark_chart.png")
