# CppAIService-Chess

基于 C++ 实现的 AI 应用服务平台，集成用户登录、AI 聊天、图像识别、语音合成、历史会话管理等功能，并在原有系统基础上扩展了 **AI 国际象棋陪练模块**。

项目采用模块化设计，通过 `Router + Handler + AIHelper` 的方式组织业务逻辑，便于后续扩展新的 AI 应用场景。

---

## 项目功能

### 1. 用户系统

- 支持用户注册、登录、退出
- 基于 Session 维护登录状态
- 登录后可进入 AI 服务菜单页
- 页面刷新和关闭时支持会话状态处理

### 2. AI 聊天助手

- 支持多模型选择
- 前端发送用户问题
- 后端通过 `AIHelper` 调用大模型接口
- 支持聊天历史记录
- 支持新建会话、切换会话、同步历史数据

### 3. AI 图像识别

- 支持上传图片
- 后端解析 Base64 图片数据
- 使用 OpenCV + ONNX Runtime 加载模型并完成图片分类
- 返回识别类别和置信度信息

### 4. 语音合成

- 支持将文本转换为语音
- 后端调用语音合成接口
- 前端可播放返回的语音结果

### 5. AI 国际象棋陪练

在原有 AI 助手平台基础上新增国际象棋陪练模块。

功能包括：

- 菜单页新增“AI 国际象棋陪练”入口
- 新增 `/chess` 页面展示棋盘
- 支持用户输入 UCI 格式走法，例如 `e2e4`
- 前端根据用户走法实时移动棋子
- 后端通过 `/chess/move` 接收走法历史
- 后端复用 `AIHelper` 调用大模型，生成 AI 推荐走法和理由
- 前端解析 AI 返回的 UCI 走法，并同步更新棋盘

示例交互：

```text
用户：e2e4

AI：
推荐走法：e7e5
理由：黑方争夺中心，并为后续马和象的出动创造空间。

技术栈：
C++17
Muduo 网络库
MySQL
RabbitMQ
OpenCV
ONNX Runtime
libcurl
nlohmann/json
HTML / CSS / JavaScript
Docker / Linux

项目结构：
CppAIService-Chess
├── AIApps/
│   └── ChatServer/
│       ├── include/
│       │   ├── ChatServer.h
│       │   ├── AIUtil/
│       │   └── handlers/
│       │       ├── ChatHandler.h
│       │       ├── AIUploadHandler.h
│       │       ├── ChatSpeechHandler.h
│       │       ├── ChessHandler.h
│       │       └── ChessMoveHandler.h
│       ├── src/
│       │   ├── ChatServer.cpp
│       │   ├── main.cpp
│       │   ├── AIUtil/
│       │   └── handlers/
│       │       ├── ChatHandler.cpp
│       │       ├── AIUploadHandler.cpp
│       │       ├── ChatSpeechHandler.cpp
│       │       ├── ChessHandler.cpp
│       │       └── ChessMoveHandler.cpp
│       └── resource/
│           ├── entry.html
│           ├── menu.html
│           ├── AI.html
│           ├── upload.html
│           └── chess.html
├── HttpServer/
│   ├── include/
│   └── src/
├── images/
├── CMakeLists.txt
└── README.md

项目总结：
本项目从通用 AI 聊天助手扩展为多功能 AI 服务平台，具备用户系统、会话管理、模型调用、图像识别、语音合成和国际象棋陪练等功能。
新增的 AI 国际象棋陪练模块通过新增页面、Handler 和路由实现，复用原有 AIHelper 调用链路，没有破坏原有系统结构，体现了项目良好的模块化设计和可扩展能力。
