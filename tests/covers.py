# Erfundene Cover nur fuer Vorschaubilder.
import cairosvg, io, os
from PIL import Image
F='font-family="Nunito" font-weight="900" text-anchor="middle"'
C={
'kometenpost':'''<rect width="256" height="256" fill="#2b1a5e"/><circle cx="196" cy="60" r="120" fill="#4a2a8f"/><circle cx="196" cy="60" r="78" fill="#7a3fc4"/>
<path d="M22 214 L150 92 L172 116 Z" fill="#ffb13d"/><path d="M52 206 L156 98 L168 112 Z" fill="#ffe08a"/><circle cx="172" cy="92" r="40" fill="#fff4d6"/><rect x="146" y="74" width="52" height="36" rx="4" fill="#ff5a5f"/><path d="M146 76 L172 98 L198 76" fill="none" stroke="#fff" stroke-width="6"/>
<g fill="#fff"><circle cx="40" cy="40" r="4"/><circle cx="92" cy="70" r="3"/><circle cx="60" cy="120" r="3"/><circle cx="226" cy="180" r="4"/><circle cx="120" cy="30" r="3"/></g>''',
'pilzgarten':'''<rect width="256" height="256" fill="#8fd9a8"/><rect y="176" width="256" height="80" fill="#3c8f5a"/><circle cx="60" cy="52" r="26" fill="#fff3b0"/>
<rect x="104" y="124" width="48" height="84" rx="20" fill="#fdf1dc"/><path d="M44 136 C44 60 212 60 212 136 Z" fill="#e8554e"/><circle cx="96" cy="104" r="13" fill="#fff"/><circle cx="142" cy="92" r="16" fill="#fff"/><circle cx="182" cy="116" r="10" fill="#fff"/>
<circle cx="118" cy="158" r="5" fill="#3b2a20"/><circle cx="140" cy="158" r="5" fill="#3b2a20"/><path d="M34 210 q14-40 28 0" fill="#f7a440"/><path d="M196 214 q16-46 32 0" fill="#b679d8"/>''',
'tiefseefunk':'''<rect width="256" height="256" fill="#06364f"/><path d="M0 90 Q64 60 128 90 T256 90 V256 H0Z" fill="#075b78"/><path d="M0 160 Q64 130 128 160 T256 160 V256 H0Z" fill="#0b8296"/>
<rect x="58" y="112" width="130" height="66" rx="33" fill="#ffd23f"/><rect x="104" y="82" width="40" height="36" rx="8" fill="#ffd23f"/><circle cx="96" cy="145" r="17" fill="#0d2b3a"/><circle cx="96" cy="145" r="10" fill="#9fe8ff"/><circle cx="146" cy="145" r="12" fill="#0d2b3a"/>
<path d="M188 145 l30-24 v48z" fill="#f08a24"/><g fill="none" stroke="#fff" stroke-width="6" stroke-linecap="round"><path d="M112 66 a16 16 0 0 1 24 0"/><path d="M100 50 a34 34 0 0 1 48 0"/></g>''',
'kartonstadt':'''<rect width="256" height="256" fill="#f6b26b"/><circle cx="190" cy="66" r="34" fill="#fff0cf"/><g><rect x="24" y="108" width="62" height="148" fill="#b5733c"/><rect x="92" y="70" width="70" height="186" fill="#8f5526"/><rect x="168" y="128" width="64" height="128" fill="#c98a4f"/></g>
<g fill="#ffe6a8"><rect x="38" y="126" width="14" height="16"/><rect x="60" y="126" width="14" height="16"/><rect x="38" y="156" width="14" height="16"/><rect x="106" y="90" width="16" height="18"/><rect x="132" y="90" width="16" height="18"/><rect x="106" y="122" width="16" height="18"/><rect x="132" y="154" width="16" height="18"/><rect x="182" y="146" width="14" height="16"/><rect x="206" y="176" width="14" height="16"/></g><rect y="226" width="256" height="30" fill="#5b3416"/>''',
'nachtzug':'''<rect width="256" height="256" fill="#141a3a"/><circle cx="70" cy="66" r="30" fill="#f4f1de"/><circle cx="82" cy="58" r="26" fill="#141a3a"/><path d="M0 190 L70 130 L120 176 L176 110 L256 188 V256 H0Z" fill="#232c5e"/>
<rect x="20" y="156" width="196" height="52" rx="14" fill="#e63f5b"/><path d="M200 156 q40 6 44 52 h-44z" fill="#e63f5b"/><g fill="#ffe28a"><rect x="38" y="168" width="28" height="20" rx="4"/><rect x="78" y="168" width="28" height="20" rx="4"/><rect x="118" y="168" width="28" height="20" rx="4"/><rect x="158" y="168" width="28" height="20" rx="4"/></g><g fill="#0b0f24"><circle cx="58" cy="212" r="12"/><circle cx="96" cy="212" r="12"/><circle cx="160" cy="212" r="12"/><circle cx="198" cy="212" r="12"/></g><rect y="224" width="256" height="6" fill="#59639c"/>''',
'eisbaecker':'''<rect width="256" height="256" fill="#ffd6e4"/><circle cx="128" cy="96" r="54" fill="#fff"/><circle cx="92" cy="128" r="42" fill="#ff9ec4"/><circle cx="164" cy="128" r="42" fill="#9be3f2"/><path d="M66 150 H190 L128 244Z" fill="#e0a458"/><path d="M92 150 L150 210 M126 150 L162 186 M164 150 L106 210 M130 150 L94 186" stroke="#b97a35" stroke-width="5"/><circle cx="128" cy="42" r="14" fill="#e63946"/>'''}
os.makedirs('tests/covers',exist_ok=True)
for n,s in C.items():
    p=cairosvg.svg2png(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256">{s}</svg>'.encode(),output_width=512)
    Image.open(io.BytesIO(p)).convert('RGB').resize((256,256),Image.LANCZOS).save(f'tests/covers/{n}.jpg',quality=92,progressive=False)
