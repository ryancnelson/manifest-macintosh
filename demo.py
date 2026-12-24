import http.server as http, subprocess, json, os, urllib.request, urllib.error, pathlib, threading, uuid, html
from pathlib import Path
from urllib.parse import parse_qs
import re

os.chdir(Path(__file__).parent)
Path("out").mkdir(exist_ok=True)
lock=threading.Lock()
examples=['Welcome','Mosaic','Undertow']
def generate(prompt):
    token=os.getenv("MODELS_TOKEN") or os.getenv("GITHUB_TOKEN")
    if not token: raise ValueError("Set a MODELS_TOKEN Codespaces secret with Models read access or use a sample.")
    rules="""Return only a complete Blood source file. Use namespace app and fn run() -> u32 needs { Desk }. One Mac Plus window up to 450 by 270 pixels. Black and white. Use only the syntax from the example. No imports, externs, FFI, file access or services beyond Desk. Handle CLOSED. Use only Desk.window, fill, frame, text, number, event, x, y, key, width, show, wait, millis. No Markdown. Service definition follows. Do not repeat it.\n""" + Path("runtime/desk.blood").read_text()+"\nExample:\n"+Path("examples/Welcome.blood").read_text()
    body={"model":os.getenv("MODEL","openai/gpt-4.1-mini"),"messages":[{"role":"system","content":rules},{"role":"user","content":prompt}],"max_tokens":3000}
    req=urllib.request.Request("https://models.github.ai/inference/chat/completions",data=json.dumps(body).encode(),headers={"Authorization":"Bearer "+token,"Content-Type":"application/json","Accept":"application/vnd.github+json"})
    try:
        with urllib.request.urlopen(req,timeout=80) as r: code=json.load(r)["choices"][0]["message"]["content"]
    except urllib.error.HTTPError as e:
        raise ValueError("GitHub Models returned HTTP %d. Check Models read permission, model availability and quota. Samples still work."%e.code)
    code=re.sub(r"^\s*```\w*\s*|\s*```\s*$","",code)
    if not code.startswith("namespace app") or re.search(r"\b(extern|import|unsafe)\b|@",code):raise ValueError("The generated file didn't match the app format. Try a simpler request.")
    return code

class Page(http.BaseHTTPRequestHandler):
    def reply(self,b,mime="text/html; charset=utf-8",status=200,file=None):
        if isinstance(b,str):b=b.encode()
        self.send_response(status)
        self.send_header("Content-Type",mime)
        self.send_header("Content-Length",str(len(b)))
        self.send_header("Cache-Control","no-store")
        if file:self.send_header("Content-Disposition",'attachment; filename="'+file+'"')
        self.end_headers()
        self.wfile.write(b)
    def do_GET(self):
        if self.path=="/":return self.reply(Path("index.html").read_bytes())
        if re.fullmatch(r"/out/[a-zA-Z0-9_]+\.(dsk|blood|png)",self.path):
            f=Path(self.path[1:])
            if f.is_file():
                if f.suffix=='.png':return self.reply(f.read_bytes(),'image/png')
                return self.reply(f.read_bytes(),"application/octet-stream",file=f.name)
        self.send_error(404)
    def do_POST(self):
        if self.path!="/build" or self.headers.get("X-Manifest")!="1":return self.send_error(403)
        if not lock.acquire(False):return self.reply("Another build is running.","text/plain",409)
        try:
            form=json.loads(self.rfile.read(min(12000,int(self.headers["Content-Length"]))))
            sample=form.get("sample")
            if sample in examples:
                name=sample
                code=Path("examples/"+sample+".blood").read_text()
            else:
                name="App"+uuid.uuid4().hex[:8]
                code=generate(form["prompt"][:2000])
            f=Path("out/"+name+".blood")
            f.write_text(code)
            p=subprocess.run(["./build",str(f)],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=300)
            if p.returncode:return self.reply(p.stdout[-1800:],"text/plain",422)
            self.reply(name,"text/plain")
        except Exception as e:self.reply(str(e),"text/plain",500)
        finally:lock.release()

if __name__=="__main__":http.ThreadingHTTPServer(("127.0.0.1",8000),Page).serve_forever()

