# W1 Lab 1A：版本控制 + 組語觀察

- 姓名：丁柏維
- GitHub 帳號：polwei06115-code
- 本週目標：熟悉 Linux Git/SSH 流程，並比較 C index 與 pointer 在 -O0/-O2 下的效能與組語差異。

## 第 1 題：Linux Terminal Git 初體驗（含 SSH Key）

### 預測結果（Prediction）
- 預期透過 ed25519 SSH 金鑰成功驗證 GitHub，並順利完成兩次 Commit / Push 與 git diff 檢視。

### 實測截圖與輸出（Evidence）
- <img width="694" height="46" alt="螢幕擷取畫面 2026-12-29 160106" src="https://github.com/user-attachments/assets/2d1aa2d1-8312-4456-b869-ea8c61617652" />
- <img width="464" height="48" alt="螢幕擷取畫面 2026-12-29 162013" src="https://github.com/user-attachments/assets/bbc528d9-2dcc-40a3-ab41-781d4ff14d72" />

### 觀察與學習心得（Reflection）
- 因與組員共用 pccuee2 的 sixseven 帳號，改用 ~/.ssh/id_ed25519_me 並透過 ~/.ssh/config 設定別名 github-me 區隔金鑰，避免覆蓋組員設定。
- 透過 git diff 確認第二次修改僅新增本段內容，再提交並推送至遠端倉庫。
## 第 2 題：C pointer、編譯器優化與組語觀察（sum_bench.c）

- **-O0（無優化）**：`sum_index` 迴圈共 11 行，`sum_ptr` 共 9 行。兩者每圈都讀寫堆疊記憶體，並以 `movl` + `cltq` 做 32 轉 64 位元符號擴展；指標版少 2 行是因為迴圈前已先算好 `end`，不用每圈重算 `arr + i * 4`。
- **-O2（開優化）**：GCC 將兩個函式都優化為 **5 行** 暫存器迴圈，迴圈前一次算好 `end`（`%rcx`），並將讀取與擴展合併為 `movslq`。`sum_index` 被自動改寫成指標遞增巡訪，破除「指標寫法一定比陣列索引快」的迷思。
<img width="358" height="59" alt="image" src="https://github.com/user-attachments/assets/4cee2fd8-6768-4599-84ff-2fd105a0805a" />

### 迴圈核心組語片段
`-O0` — `sum_index`（`.L5`～`.L4`，11 行）：
```asm
.L5:
        movq    -16(%rbp), %rax
        leaq    0(,%rax,4), %rdx
        movq    -24(%rbp), %rax
        addq    %rdx, %rax
        movl    (%rax), %eax
        cltq
        addq    %rax, -8(%rbp)
        addq    $1, -16(%rbp)
.L4:
        movq    -16(%rbp), %rax
        cmpq    -32(%rbp), %rax
        jb      .L5
.L9:
        movq    -16(%rbp), %rax
        leaq    4(%rax), %rdx
        movq    %rdx, -16(%rbp)
        movl    (%rax), %eax
        cltq
        addq    %rax, -8(%rbp)
.L8:
        movq    -16(%rbp), %rax
        cmpq    -24(%rbp), %rax
        jb      .L9
.L3:
        movslq  (%rdi), %rdx
        addq    $4, %rdi
        addq    %rdx, %rax
        cmpq    %rcx, %rdi
        jne     .L3
.L8:
        addq    $4, %rdi
        movslq  -4(%rdi), %rdx
        addq    %rdx, %rax
        cmpq    %rdi, %rcx
        ja      .L8
