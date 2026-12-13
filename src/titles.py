import csv,glob
from PIL import Image,ImageDraw,ImageFont,ImageFilter
rows=list(csv.reader(open('../labels.csv',encoding='utf-8-sig')))[1:]
assert len(rows)==36 and sum(bool(r[3]) for r in rows)==18
fonts='/System/Library/Fonts/Supplemental/'
font=ImageFont.truetype(glob.glob('/System/Library/AssetsV2/*/*/AssetData/Xingkai.ttc')[0],172,index=0)
def text(d,txt,f,cx,cy):
 l,u,r,b=d.textbbox((0,0),txt,font=f)
 d.text((round(cx-(r+l)*.5),round(cy-(b+u)*.5)),txt,fill=255,font=f)
with open('words2','wb') as w:
 for s in ['鼓 浪 屿','There’s','more to','discover','厦 门']:
  a=Image.new('L',(2160,2880));d=ImageDraw.Draw(a)
  if s in ['鼓 浪 屿','厦 门']:
   text(d,s,ImageFont.truetype(fonts+'Songti.ttc',240 if s=='鼓 浪 屿' else 256),1080,688)
   text(d,'K  U  L  A  N  G  S  U' if s=='鼓 浪 屿' else 'X  I  A  M  E  N',ImageFont.truetype(fonts+'Times New Roman.ttf',66),1080,926)
  else:text(d,s,ImageFont.truetype(fonts+'Times New Roman.ttf',444),1080,1196)
  w.write(a.tobytes())
cache={'':bytes(1280*384*4)}
with open('labels','wb') as w:
 for row in rows:
  txt=row[3]
  if txt not in cache:
   m=Image.new('L',(1280,384))
   text(ImageDraw.Draw(m),txt,font,640,192)
   layer=Image.new('RGBA',m.size)
   for radius,blur,dy,opacity in [(73,44,8,112),(25,14,8,166),(9,2.8,4,149)]:
    shadow=Image.new('RGBA',m.size,(12,8,5,0))
    q=m.resize((640,192),Image.Resampling.LANCZOS).filter(ImageFilter.MaxFilter(radius//2+1)).filter(ImageFilter.GaussianBlur(blur/2)).resize(m.size,Image.Resampling.LANCZOS)
    shadow.putalpha(q.point(lambda x:round(x*opacity/255)))
    layer.alpha_composite(shadow,(0,dy))
   layer.paste((255,244,214,255),(0,0,*m.size),m)
   cache[txt]=layer.tobytes()
  w.write(cache[txt])
