# 資料結構作業三：AVL Tree

截止日期：2026/12/11（五）23:59（臺灣時間，UTC+8）

學號：114703059　姓名：李秉澄
執行環境：`Windows 11 (x86_64), g++ (MinGW-W64 x86_64-ucrt-posix-seh) 14.2.0 (-std=c++20), python 3.10.11`

`GNU/Linux (Arch Linux, x86_64, Linux 6.18.65-1-lts), g++ (GCC 16.2.1, -std=c++20), Python 3.14.10`

## 一、分工

- 依作業說明完成 search_tree.hpp 的 TODO 1 與 avl_tree.hpp 的 TODO 2–5。符合操作規格即可自由選擇實作方式，不必照抄投影片程式碼。
- 除 spec 允許的標準庫 include 外，只修改指定的 BEGIN/END TODO 區塊；private 輔助函式可放在指定 PRIVATE HELPERS 區塊。保留標記及其餘內容。
- entry.hpp、binary_tree.hpp、trace.hpp、test_support.hpp、public_tests.cpp、run_public_tests.py、driver.cpp 由教師提供。尚未完成的 TODO 會丟出 std::logic_error，公開測試失敗是預期行為。
- 本檔只需填寫學號、姓名、執行環境，另填 ai_disclosure.md。

## 二、公開測試

本機可使用其他編譯器開發，但程式須相容於助教環境。

在解壓縮後的 HW3_starter 目錄中執行（需要 g++、Python 3）：

~~~bash
python3 run_public_tests.py
~~~

成功時顯示 `10/10 public cases passed.`。程式以獨立程序執行每一組，單組崩潰或逾時不影響其他組。也可不使用 Python，直接編譯並指定單組執行：

~~~bash
g++ -std=c++20 -O2 -Wall -Wextra -pedantic public_tests.cpp -o public_tests
./public_tests list
./public_tests restructure_ll
./public_tests delete_cascade
~~~

`list` 列出所有公開測試名稱。每組會顯示 PASS 或 FAIL。Windows 可依環境使用 `python`、`public_tests.exe`；若使用 clang++，可設定 CXX=clang++ 或替換編譯指令。


在 `AVLTree` 中呼叫 base class 成員時，須使用合法的 dependent-name 寫法（如 `this->root()`、`ST::root()` 或合法的 `using` 宣告）。若公開測試發生崩潰，Linux 上可用 sanitizer 協助定位：

~~~bash
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer public_tests.cpp -o public_tests_debug
./public_tests_debug insert_single
~~~

請以 UTF-8 存檔，避免整份 header 自動排版；可依 spec 新增 C++20 標準庫 include，提交前移除除錯輸出。

## 三、觀察操作過程

~~~bash
g++ -std=c++20 -O2 -Wall -Wextra -pedantic driver.cpp -o driver
./driver < examples/01_double_rotation.in
./driver < examples/02_deletion_tie.in
./driver < examples/03_cascade.in
~~~

examples/ 內附對應的 `.out` 預期輸出。亦可執行 `./driver` 後逐行輸入指令。

| 指令 | 說明 |
|---|---|
| INSERT k v | 插入 entry、顯示修復事件及結果 |
| ERASE k | 依 key 刪除、顯示修復事件及結果 |
| ERASE_ITER k | 找到 key 後以 iterator 刪除；找不到時回報錯誤 |
| FIND k | 顯示找到的 key/value 或 NOT_FOUND |
| PRINT | 顯示 preorder（含 external markers） |
| CHECK | 顯示 validator 結果 |
| SIZE | 顯示 entry 數量 |
| QUIT | 結束 |

每次更新會顯示 restructuring trace、restructuring count、elementary rotation count、preorder 和 validation result。driver 供觀察；評分依正式的 API 與結構測試。

## 四、繳交

依作業說明將 search_tree.hpp、avl_tree.hpp、README.md、ai_disclosure.md 四個檔案放入 studentID_HW3.zip。教師的支援檔、執行檔與 examples 不需繳交。批改時使用教師原版固定程式碼與你的 TODO／helper 內容。
