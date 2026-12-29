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
