# URL Shortener（短链接生成系统）

基于 FastAPI + SQLite 开发的轻量级短链接服务，支持短链生成、跳转重定向、访问统计与前缀搜索。

## 技术栈

- Python 
- FastAPI
- SQLite 
- Pydantic

## 功能特性

- 生成 6 位随机短码，将长链接映射为短链接
- 访问短码自动 302 跳转到原始网址
- 记录每条短链接的创建时间与访问次数
- 支持按短码前缀模糊搜索
- 统一 JSON 格式的错误返回

### 1. 进入项目目录
```在命令行进入项目文件夹（例如 D:\SDcode\launch）```

### 2. 创建虚拟环境并安装依赖
python -m venv venv
.\venv\Scripts\activate
pip install -r requirements.txt

### 3. 启动服务
```uvicorn main:app --reload```

### 4. 访问接口文档
浏览器打开 http://127.0.0.1:8000/docs ，即可在 Swagger UI 中测试所有接口。

## 接口说明

| 方法  |         路径        |                      说明                        |
|------|---------------------|--------------------------------------------------|
| POST | /shorten            | 生成短链接，请求体 {"original_url": "https://..."} |
| GET  | /{short_code}       | 访问短码，自动跳转到原网址                          |
| GET  | /stats/{short_code} | 查看短链接的访问统计                               |
| GET  | /search?prefix=xx   | 按前缀搜索短链接                                   |

## 核心设计

- **数据库**：SQLite 单表存储，字段包含 short_code（主键）、original_url、clicks、created_at
- **路由顺序**：静态路由 /search、/stats/{code} 写在动态路由 /{short_code} 之前，避免路由被拦截
- **SQL 查询**：搜索接口使用 LIKE ? 参数化查询拼接 % 通配符，防止 SQL 注入

url-shortener/ 
├── main.py                               # 核心入口文件，包含 API 路由与逻辑
├── requirements.txt                      # Python 依赖包列表
├── shortener.db                          # SQLite 数据库文件 (自动生成)
├── .gitignore                            # Git 忽略配置
├── README.md                             # 项目说明文档
└── URL Shortener.postman_collection.json # Postman 测试集合