# NGUYÊN LÝ VÀ MÔ THỨC PHÁT TRIỂN HỆ PHÂN TÁN
Bài tập chương 4: Đồng bộ hóa

## Installation
1. Java
    - Cài JDK 17+ (hoặc JDK 8 cũng chạy được).
    - Mở VS Code, cài extensions:
        - Extension Pack for Java
        - Debugger for Java

2. C
    - Cài gcc và thư viện pthread
    - Mở VS Code, cài + extension C/C++.

## Part 1: Triển khai đồng bộ các luồng trong một chương trình đa luồng sử dụng ngôn ngữ Java.

Build and run:
```java
javac *.java
java Main
```

## Part 2: Lập trình song song với đoạn găng (ngôn ngữ C).

Build all: 
```
make
```

Build 1 file: 
```
make simple
```

Run: 
```c
./simple
```

Delete .exe: 
```
make clean
```

#### Câu 4
```
./simple
```

#### Câu 5
```
./without-lock 5
```

#### Câu 6
```c
./naive-lock 8
```

#### Câu 7
Run:
```c
./mutex-lock-banking 8
```
- Dùng 1 pthread_mutex_t cho cả đoạn giao dịch — an toàn nhưng có thể gây tắc nhiều hơn.
- Kết quả mong đợi: Balance trùng với INIT_BALANCE + credits - debits (đúng) — nhưng throughput có thể thấp hơn fine-lock.

#### Câu 8
```c
./fine-locking-bank 8
```

Fine locking thường tăng throughput so với coarse (mutex đơn) khi các biến được cập nhật độc lập. Tuy nhiên nếu một giao dịch cần cập nhật nhiều biến phải lock nhiều mutex theo thứ tự sai, có thể gây deadlock.

+ Nhắc lại 2 cơ chế:
    1. Coarse Locking (mutex-lock-banking.c):
        - Dùng một mutex duy nhất để bảo vệ toàn bộ đoạn găng (cả balance, credits, debits).
        - Ưu điểm: dễ cài đặt, đảm bảo đúng kết quả.
        - Nhược điểm: ít song song → mọi giao dịch phải xếp hàng, dù chỉ thao tác một biến.

    2. Fine Locking (fine-locking-bank.c):
        - Dùng nhiều mutex (ở đây là 3: b_lock, c_lock, d_lock).
        - Mỗi thread chỉ khóa biến mà nó cần thao tác.
        - Ưu điểm: tận dụng song song tốt hơn, giảm độ nghẽn.
        - Nhược điểm: phức tạp hơn, có nguy cơ deadlock nếu khóa nhiều biến theo thứ tự sai.

+ Thực nghiệm gợi ý: Thông số:
        - NUM_TRANS = 100000 (hoặc cao hơn).
        - n_threads = 8, 16, 32 để tăng mức độ cạnh tranh.
        - Chạy nhiều lần, ghi lại thời gian.

#### Câu 9
```c
./deadlocks-test
```

Chương trình có thể deadlock (đứng im) do fun_1 lock a then b, fun_2 lock b then a → hai thread chờ nhau. Nếu không deadlock (tùy timing), kết quả a/b = 20000. Nếu deadlock xảy ra, chương trình sẽ treo và không in kết quả.



Một vài lưu ý thực tế:
- Khi so sánh performance Coarse vs Fine locking, hãy đo thực thời gian (ví dụ dùng time hoặc clock_gettime) trên cùng ngữ cảnh, tăng NUM_TRANS và n_threads để thấy khác biệt. - Fine-locking thường nhanh hơn khi các cập nhật độc lập xảy ra nhiều.
rand()/srand() không an toàn đa luồng; mình dùng rand_r(&seed) để có seed per-thread.
- Trên Windows (MSYS2) dùng ./program.exe thay vì ./program.
- Deadlock có thể không xuất hiện mỗi lần — nó phụ thuộc vào timing; để dễ dẫn tới deadlock, tăng vòng lặp (ví dụ 100000) và chạy nhiều lần.