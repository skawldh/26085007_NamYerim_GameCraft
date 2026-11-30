$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$resourceRoot = Join-Path (Split-Path $PSScriptRoot -Parent) 'resource'
New-Item -ItemType Directory -Force (Join-Path $resourceRoot 'image'), (Join-Path $resourceRoot 'sound') | Out-Null

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;

public static class LumenAssets
{
    static Color C(int r, int g, int b) { return Color.FromArgb(r,g,b); }
    static void Box(Graphics g, Color c, float x, float y, float w, float h)
    { using(var b=new SolidBrush(c)) g.FillRectangle(b,x,y,w,h); }
    static void Oval(Graphics g, Color c, float x, float y, float w, float h)
    { using(var b=new SolidBrush(c)) g.FillEllipse(b,x,y,w,h); }
    static void Poly(Graphics g, Color c, params float[] xy)
    {
        var points=new PointF[xy.Length/2];
        for(int i=0;i<points.Length;i++) points[i]=new PointF(xy[i*2],xy[i*2+1]);
        using(var b=new SolidBrush(c)) g.FillPolygon(b,points);
    }
    static void Image(string root,string name,int w,int h,Action<Graphics> draw)
    {
        using(var bmp=new Bitmap(w,h,PixelFormat.Format32bppArgb))
        using(var g=Graphics.FromImage(bmp))
        {
            g.Clear(Color.Transparent);
            g.SmoothingMode=SmoothingMode.AntiAlias;
            draw(g);
            bmp.Save(Path.Combine(root,"image",name+".png"),ImageFormat.Png);
        }
    }
    public static void Generate(string root)
    {
        Image(root,"player_run",256,64,g=>{
            for(int i=0;i<4;i++) {
                float x=i*64;
                Oval(g,C(245,247,240),x+1,2,62,61);
                Oval(g,C(222,229,219),x+8,40,45,18);
                Oval(g,Color.White,x+12,9,16,8);
                Oval(g,C(33,49,53),x+37,23,5,8);
                Oval(g,C(33,49,53),x+50,23,5,8);
                using(var pen=new Pen(C(68,91,84),1.5f))
                    g.DrawArc(pen,x+41,29,10,8,20,140);
                Oval(g,C(245,247,240),x+(i%2==0?5:33),53,24,11);
            }
        });
        Image(root,"shard",32,48,g=>{
            Poly(g,C(237,184,92),16,1,31,24,16,47,1,24);
            Poly(g,C(255,227,153),16,1,16,47,1,24);
            Poly(g,Color.White,16,6,19,24,16,38,12,24);
        });
        Image(root,"thorns",128,64,g=>{
            using(var pen=new Pen(C(141,146,144),8)) {
                g.DrawBezier(pen,1,58,29,26,77,75,125,39);
                g.DrawBezier(pen,13,64,45,42,82,37,116,64);
            }
            for(int i=0;i<5;i++)
                Poly(g,C(173,177,171),i*25,61,i*25+9,2+i%2*12,i*25+23,57);
        });
        Image(root,"smoke",160,120,g=>{
            for(int i=0;i<11;i++)
                Oval(g,Color.FromArgb(115,162,169,170),i*12-4,9+i%3*7,52,82);
            for(int i=0;i<7;i++)
                Oval(g,Color.FromArgb(150,183,187,185),i*22-6,39,48,71);
        });
        Image(root,"scrap",128,64,g=>{
            Poly(g,C(74,82,100),0,64,12,22,49,34,62,2,95,17,128,64);
            Box(g,C(125,137,155),8,30,45,28);
            Box(g,C(174,155,148),63,13,37,45);
            Box(g,C(79,94,113),70,23,21,21);
            using(var pen=new Pen(C(190,184,170),4)) g.DrawLine(pen,7,63,112,39);
        });
        Image(root,"trap",128,64,g=>{
            Oval(g,C(85,106,85),1,45,126,18);
            for(int i=0;i<6;i++)
                Poly(g,C(199,191,155),i*20+2,52,i*20+10,5+i%2*10,i*20+21,52);
            Oval(g,C(66,84,68),39,43,50,19);
        });
        Image(root,"sign",160,128,g=>{
            using(var pen=new Pen(C(68,77,98),5)) {
                g.DrawLine(pen,20,0,20,22);
                g.DrawLine(pen,140,0,140,22);
            }
            Box(g,C(58,71,88),0,20,160,84);
            Box(g,C(173,131,149),4,24,152,76);
            Box(g,C(46,55,70),8,28,144,68);
            Box(g,C(173,131,149),12,88,136,3);
        });
        Image(root,"umbrella",160,128,g=>{
            Poly(g,C(154,163,190),1,65,24,25,79,1,134,25,159,65);
            Poly(g,C(119,134,165),1,65,79,1,42,63);
            Poly(g,C(182,176,194),79,1,159,65,119,62);
            Box(g,C(90,109,132),77,62,5,43);
            using(var p=new Pen(C(90,109,132),5)) g.DrawArc(p,59,94,23,22,0,180);
            Oval(g,Color.FromArgb(75,162,179,192),56,79,46,49);
        });
        Image(root,"hawk",160,100,g=>{
            Poly(g,C(87,78,91),0,6,61,32,81,8,100,32,160,5,119,68,95,72,82,95,68,70,43,63);
            Poly(g,C(155,132,142),20,20,62,41,81,19,100,41,141,20,111,56,51,56);
            Poly(g,C(231,201,141),76,55,59,65,80,68);
            Oval(g,C(255,235,182),86,39,5,5);
        });
        Image(root,"tree",192,256,g=>{
            Box(g,C(92,110,95),87,113,19,143);
            Poly(g,C(120,154,125),96,0,183,146,9,146);
            Poly(g,C(145,174,139),96,35,191,198,1,198);
            Poly(g,C(169,194,151),96,75,176,214,16,214);
            Box(g,Color.FromArgb(40,236,240,207),94,148,4,102);
        });
        Image(root,"mailbox",320,280,g=>{
            Oval(g,Color.FromArgb(50,0,0,0),34,255,260,20);
            Box(g,C(123,123,120),149,119,19,145);
            Box(g,C(158,158,150),154,119,5,145);
            Oval(g,C(151,155,152),43,26,232,142);
            Box(g,C(151,155,152),43,93,232,90);
            Oval(g,C(74,82,83),58,45,112,126);
            Box(g,C(74,82,83),58,110,112,60);
            Box(g,C(212,201,169),73,118,82,39);
            Poly(g,C(238,225,188),73,118,114,143,155,118);
            Box(g,C(230,207,155),249,27,5,80);
            Box(g,C(230,207,155),254,27,32,21);
            using(var p=new Pen(C(208,212,204),3)) g.DrawArc(p,42,26,232,142,180,180);
        });
        Color[] top={C(36,41,48),C(24,40,51),C(59,62,91),C(157,204,206)};
        Color[] bottom={C(82,88,91),C(74,112,104),C(180,152,161),C(239,227,179)};
        for(int stage=0;stage<4;stage++) {
            int s=stage;
            Image(root,"sky_"+(s+1),960,540,g=>{
                using(var b=new LinearGradientBrush(new Rectangle(0,0,960,540),top[s],bottom[s],90))
                    g.FillRectangle(b,0,0,960,540);
                if(s>=2) {
                    Oval(g,s==3?C(255,239,189):C(216,188,185),680,91,100,100);
                    for(int i=0;i<4;i++) {
                        Oval(g,Color.FromArgb(s==3?130:45,246,239,223),80+i*245,87+i%2*62,146,22);
                        Oval(g,Color.FromArgb(65,246,239,223),110+i*245,73+i%2*62,80,32);
                    }
                } else {
                    Oval(g,Color.FromArgb(18,200,215,202),188,61,610,380);
                }
            });
            Image(root,"scenery_"+(s+1),960,540,g=>{
                if(s<2) {
                    for(int i=0;i<9;i++) {
                        Poly(g,s==0?C(58,64,68):C(43,72,76),i*130-90,441,i*130+40,140+(i%3)*39,i*130+155,441);
                        Poly(g,s==0?C(46,53,58):C(34,61,65),i*160-65,448,i*160+50,264+(i%2)*32,i*160+161,448);
                    }
                    for(int i=0;i<10;i++)
                        Poly(g,s==0?C(31,38,44):C(25,44,53),i*110-50,0,i*110+38,104+i%3*18,i*110+108,0);
                } else if(s==2) {
                    for(int i=0;i<14;i++) {
                        int x=i*79-18, h=140+(i*37)%148;
                        Box(g,C(76+i%3*9,81+i%3*8,104+i%3*6),x,426-h,64,h);
                        Box(g,C(67,73,94),x+8,417-h,40,12);
                        for(int row=0;row<6;row++)
                            for(int col=0;col<3;col++)
                                Box(g,Color.FromArgb(90+(row+col)%2*65,209,179,168),x+10+col*16,444-h+row*22,6,10);
                    }
                } else {
                    for(int i=0;i<5;i++) {
                        Oval(g,C(147,180,154),i*240-120,266+i%2*25,420,330);
                        Oval(g,C(173,196,157),i*260-100,333+i%2*21,400,230);
                    }
                    for(int i=0;i<24;i++) {
                        int x=i*43+5;
                        Box(g,C(138,166,125),x,400+i%3*5,2,30);
                        Oval(g,i%2==0?C(241,226,173):C(231,190,178),x-3,396+i%3*5,8,8);
                    }
                }
            });
        }
        Sound(root,"jump",0.16,330,590,0.16);
        Sound(root,"double_jump",0.21,470,880,0.15);
        Sound(root,"slide",0.16,160,85,0.09);
        for(int i=0;i<4;i++) Sound(root,"collect_"+i,0.24,523.25*Math.Pow(2,i/4.0),523.25*Math.Pow(2,i/4.0),0.12);
        Sound(root,"hit",0.34,140,38,0.16);
        Sound(root,"transition",0.85,220,740,0.09);
        Sound(root,"finish",1.5,440,880,0.10);
        Wave(root,"ambient",16,(t)=>{
            double[] notes={130.8128,164.8138,195.9977,146.8324};
            double sum=0;
            for(int i=0;i<4;i++)
                sum+=Math.Sin(2*Math.PI*notes[i]*t)*Math.Pow(Math.Sin(Math.PI*((t+i*4)%16)/16),2)*0.019;
            return sum*Math.Pow(Math.Sin(Math.PI*t/16),2);
        });
    }
    static void Sound(string root,string name,double duration,double start,double end,double volume)
    {
        Wave(root,name,duration,t=>{
            double p=t/duration;
            double phase=2*Math.PI*(start*t+(end-start)*t*t/(2*duration));
            return (Math.Sin(phase)+0.24*Math.Sin(phase*2))*volume*Math.Pow(Math.Sin(Math.PI*p),2)*Math.Exp(-p*2);
        });
    }
    static void Wave(string root,string name,double duration,Func<double,double> sample)
    {
        const int rate=22050;
        int count=(int)(duration*rate);
        using(var stream=File.Create(Path.Combine(root,"sound",name+".wav")))
        using(var writer=new BinaryWriter(stream)) {
            writer.Write(System.Text.Encoding.ASCII.GetBytes("RIFF"));
            writer.Write(36+count*2);
            writer.Write(System.Text.Encoding.ASCII.GetBytes("WAVEfmt "));
            writer.Write(16); writer.Write((short)1); writer.Write((short)1);
            writer.Write(rate); writer.Write(rate*2); writer.Write((short)2); writer.Write((short)16);
            writer.Write(System.Text.Encoding.ASCII.GetBytes("data")); writer.Write(count*2);
            for(int i=0;i<count;i++) writer.Write((short)(Math.Max(-0.95,Math.Min(0.95,sample((double)i/rate)))*32767));
        }
    }
}
'@
[LumenAssets]::Generate($resourceRoot)
Write-Output 'Generated original PNG placeholders and PCM WAV sounds.'
