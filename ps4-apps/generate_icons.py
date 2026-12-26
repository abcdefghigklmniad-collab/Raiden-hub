from PIL import Image, ImageDraw, ImageFont
import os
for app,title,accent in [("ray-optimizer","RAY OPTIMIZER",(28,170,235)),("raycraft-manager","RAYCRAFT",(65,190,125))]:
    folder=os.path.join("ps4-apps",app,"sce_sys")
    os.makedirs(os.path.join(folder,"about"),exist_ok=True)
    im=Image.new("RGB",(512,512),(8,15,29)); d=ImageDraw.Draw(im)
    d.rounded_rectangle((28,28,484,484),radius=58,outline=accent,width=12)
    d.rounded_rectangle((64,64,448,448),radius=42,fill=(17,31,52))
    d.rectangle((92,112,112,400),fill=accent)
    try:
        font=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",42)
        small=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",23)
    except OSError:
        font=ImageFont.load_default(); small=font
    d.text((142,190),title,font=font,fill=(245,250,255))
    d.text((142,258),"PS4 SLIM",font=small,fill=accent)
    d.text((142,306),"RAY GAMES",font=small,fill=(170,194,215))
    im.save(os.path.join(folder,"icon0.png"),"PNG")
