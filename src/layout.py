import subprocess as sp
from PIL import Image,ImageFont,ImageDraw
# Timebase: 24 fps. Source timeline: zahT3/china, cut_v8 through cut_v915
cut=[0,55,80,105,130,155,167,179,191,204,216,229,241,254,266,279,303,316,322,328,353,365,376,390,401,413,424,430,435,440,445,451,456,461,466,477,576]
seq=[12,5,4,0,1,32,35,11,10,13,15,38,3,16,22,36,37,25,25,18,40,41,6,26,7,8,27,33,17,30,34,28,20,29,42,9]
open('data.h','w').write('int cut[]={'+','.join(map(str,cut))+'},seq[]={'+','.join(map(str,seq))+'};')
