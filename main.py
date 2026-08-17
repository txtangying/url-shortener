from fastapi import FastAPI, Body
from pydantic import BaseModel
import sqlite3
import random

app = FastAPI()

# 初始化数据库
def init_db():
    conn = sqlite3.connect('shortener.db')
    cursor = conn.cursor()
    cursor.execute('''
        CREATE TABLE IF NOT EXISTS urls (
            short_code TEXT PRIMARY KEY,
            original_url TEXT NOT NULL,
            clicks INTEGER DEFAULT 0,
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        )
    ''')
    conn.commit()
    conn.close()

init_db()

# 定义数据模型
class UrlInput(BaseModel):
    original_url: str

# 生成短链接
@app.post("/shorten")
def create_short_url(input_data: UrlInput):
    chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
    short_code = "".join(random.choices(chars, k=6))
    original_url = input_data.original_url

    conn = sqlite3.connect('shortener.db')
    cursor = conn.cursor()
    cursor.execute('INSERT INTO urls (short_code, original_url) VALUES (?, ?)', (short_code, original_url))
    conn.commit()
    conn.close()

    return {
        "short_code": short_code,
        "original_url": original_url,
        "message": "短链接创建成功"
    }

# 按前缀搜索
@app.get("/search")
def search_urls(prefix: str):
    if not prefix:
        return {"error": "请输入前缀"}
    conn = sqlite3.connect('shortener.db')
    cursor = conn.cursor()
    cursor.execute("SELECT short_code, original_url FROM urls WHERE short_code LIKE ?", (prefix + '%',))
    rows = cursor.fetchall()
    conn.close()
    if not rows:
        return {"error": "短码不存在"}
    results = [{"short_code": row[0], "original_url": row[1]} for row in rows]
    return {"results": results}

# 访问统计    
@app.get("/stats/{short_code}")
def get_stats(short_code: str):
    conn = sqlite3.connect('shortener.db')
    cursor = conn.cursor()
    cursor.execute('SELECT clicks, created_at FROM urls WHERE short_code = ?', (short_code,))
    row = cursor.fetchone()
    conn.close()
    if row is None:
        return {"error": "短链接不存在"}
    return {
        "short_code": short_code,
        "click_count": row[0],
        "created_at": row[1]
    }

# 短码跳转    
@app.get("/{short_code}")
def redirect_to_url(short_code: str):
    conn = sqlite3.connect('shortener.db')
    cursor = conn.cursor()
    
    # 1. 先查到这条记录
    cursor.execute('SELECT original_url, clicks FROM urls WHERE short_code = ?', (short_code,))
    row = cursor.fetchone()
    
    if row is None:
        conn.close()
        return {"error": "短链接不存在"}
    
    original_url = row[0]
    current_clicks = row[1]
    
    # 2. 点击量 +1 并写回数据库
    new_clicks = current_clicks + 1
    cursor.execute('UPDATE urls SET clicks = ? WHERE short_code = ?', (new_clicks, short_code))
    conn.commit()
    conn.close()
    
    from fastapi.responses import RedirectResponse
    return RedirectResponse(url=original_url)
    
@app.get("/")
def read_root():
    return {"message": "服务运行中"}