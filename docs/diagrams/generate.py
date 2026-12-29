"""Generate exact, editable SVG learning diagrams using Python's standard library."""
from pathlib import Path
from html import escape
import math

ROOT = Path(__file__).resolve().parents[2]
INK, MUTED, LINE = '#15263c', '#586b80', '#d7e1ea'
BLUE, TEAL, ORANGE, RED = '#2563eb', '#008b83', '#d18b16', '#e34a52'
PALE, BG = '#edf4fc', '#f7f9fc'
SLUGS = [
    '00-setup',
    '01-window-context',
    '02-color-buffers',
    '03-triangle-shaders',
    '04-renderer-structure',
    '05-transforms-3d',
    '06-camera-input',
    '07-qt-editor',
    '08-assets-scenes',
    '09-mesh-workshop',
    '10-image-workshop',
    '11-material-lighting',
    '12-rendering-effects',
    '13-animation-particles',
    '14-performance',
]

class Diagram:
    def __init__(self, number, title, subtitle):
        self.items = []
        self.rect(0,0,1400,820,BG)
        self.text(56,51, f'OPENGL JOURNEY  /  {number:02}', 18, TEAL, True)
        self.text(56,111,title,42,INK,True)
        self.text(56,153,subtitle,23,MUTED)
        self.line(56,183,1344,183,LINE,2)
    def add(self, tag, **a):
        self.items.append('<'+tag+' '+' '.join(f'{k.replace("_","-")}="{escape(str(v),quote=True)}"' for k,v in a.items())+'/>')
    def rect(self,x,y,w,h,fill='white',stroke='none',rx=0):
        self.add('rect',x=x,y=y,width=w,height=h,rx=rx,fill=fill,stroke=stroke,stroke_width=2)
    def line(self,x1,y1,x2,y2,color=LINE,width=3):
        self.add('line',x1=x1,y1=y1,x2=x2,y2=y2,stroke=color,stroke_width=width)
    def poly(self,pts,fill='none',stroke=BLUE,width=3):
        self.add('polygon',points=' '.join(f'{x},{y}' for x,y in pts),fill=fill,stroke=stroke,stroke_width=width)
    def circle(self,x,y,r,fill=BLUE):
        self.add('circle',cx=x,cy=y,r=r,fill=fill)
    def text(self,x,y,s,size=24,color=INK,bold=False,anchor='start'):
        self.items.append(f'<text x="{x}" y="{y}" font-size="{size}" fill="{color}" font-weight="{700 if bold else 400}" text-anchor="{anchor}">{escape(s)}</text>')
    def arrow(self,x1,y1,x2,y2,color=BLUE,width=3):
        self.line(x1,y1,x2,y2,color,width)
        a=math.atan2(y2-y1,x2-x1)
        pts=[(x2,y2),(x2-13*math.cos(a-.45),y2-13*math.sin(a-.45)),(x2-13*math.cos(a+.45),y2-13*math.sin(a+.45))]
        self.poly(pts,color,color,1)
    def box(self,x,y,w,h,title,sub='',color=BLUE):
        self.rect(x,y,w,h,'white',LINE,16)
        self.rect(x,y,6,h,color,rx=3)
        self.text(x+22,y+39,title,25,color,True)
        if sub:self.text(x+22,y+76,sub,20,MUTED)
    def screen(self,x,y,w,h,color,title):
        self.rect(x,y,w,h,'white',LINE,12)
        self.rect(x+2,y+2,w-4,34,PALE)
        self.circle(x+17,y+18,4,RED)
        self.circle(x+32,y+18,4,ORANGE)
        self.text(x+49,y+25,title,16,MUTED)
        self.rect(x+12,y+46,w-24,h-58,color)
    def cube(self,x,y,s,color=BLUE,filled=True):
        a=[(x,y),(x+s,y),(x+s,y+s),(x,y+s)]
        dx,dy=s*.35,-s*.3
        b=[(px+dx,py+dy) for px,py in a]
        self.poly(a,PALE if filled else 'none',color,3)
        self.poly([a[0],b[0],b[1],a[1]],'#dbeafe' if filled else 'none',color,3)
        self.poly([a[1],b[1],b[2],a[2]],'#bfdbfe' if filled else 'none',color,3)
    def footer(self,s):
        self.rect(56,740,1288,52,PALE,rx=12)
        self.text(80,774,s,23,INK)
    def save(self,n):
        out=ROOT/'lessons'/SLUGS[n]/'images'/'concept.svg'
        out.parent.mkdir(parents=True,exist_ok=True)
        content='<svg xmlns="http://www.w3.org/2000/svg" width="1400" height="820" viewBox="0 0 1400 820" role="img">'
        content+='<title>'+escape(SLUGS[n])+'</title><g font-family="Malgun Gothic, Apple SD Gothic Neo, Noto Sans KR, sans-serif">'
        out.write_text(content+'\n'.join(self.items)+'</g></svg>\n',encoding='utf-8')

def setup():
    d=Diagram(0,'CMake는 빌드를 준비한다','선택한 학습 코드 → 컴파일 → 링크 → 실행 파일')
    d.box(56,218,365,104,'루트 CMakeLists.txt','공통 설정 · LESSON 선택')
    d.box(56,372,365,104,'02 / CMakeLists.txt','실행 타깃에 src/main.cpp 등록')
    d.arrow(238,322,238,370)
    d.text(262,354,'add_subdirectory',19,TEAL)
    for x,label,active in [(510,'00-setup',False),(788,'01-window',False),(1066,'02-color',True)]:
        d.rect(x,235,248,70,PALE if active else 'white',TEAL if active else LINE,12)
        d.text(x+124,279,label,24,TEAL if active else MUTED,active,'middle')
    d.text(514,350,'-DLESSON=02-color-buffers',27,TEAL,True)
    d.text(514,394,'-B 는 빌드 결과를 저장할 폴더',24,MUTED)
    d.text(514,434,'LESSON은 이 프로젝트가 만든 선택 변수',24,MUTED)
    for x,title,sub in [(56,'main.cpp','소스 코드'),(398,'오브젝트 파일','컴파일 결과'),(740,'링커','필요한 라이브러리 연결'),(1082,'실행 파일','opengl_journey')]:
        d.box(x,554,262,110,title,sub)
    for x in [318,660,1002]:d.arrow(x+8,608,x+70,608)
    d.text(342,585,'컴파일',17,MUTED)
    d.footer('구성은 빌드 설명서를 만드는 일. 실제 컴파일은 cmake --build에서 진행한다.')
    d.save(0)

def context():
    d=Diagram(1,'창과 컨텍스트는 역할이 다르다','창은 표시 영역 · 컨텍스트는 OpenGL 상태와 자원을 관리하는 환경')
    d.box(56,227,420,108,'glfwCreateWindow(...)','창 + OpenGL 컨텍스트 생성')
    d.screen(890,227,420,310,'#e7edf4','OpenGL Journey')
    d.text(1100,394,'화면에 보이는 창',30,INK,True,'middle')
    d.box(510,418,320,230,'OpenGL Context','지우기 색 · 연결된 셰이더',TEAL)
    d.text(534,535,'버퍼 · 텍스처',23,MUTED)
    d.text(534,582,'깊이 검사 등 상태',23,MUTED)
    d.arrow(476,281,860,281)
    d.arrow(464,335,554,412,TEAL)
    d.box(56,470,390,110,'현재 스레드','여기서 OpenGL 함수를 호출')
    d.arrow(446,525,505,525,TEAL)
    d.text(57,630,'glfwMakeContextCurrent(window)',25,TEAL,True)
    d.arrow(830,462,886,462,MUTED)
    d.text(950,593,'컨텍스트가 이 창과 연결됨',22,MUTED)
    d.footer('컨텍스트 생성과 선택은 별개. OpenGL 명령은 현재 스레드가 선택한 컨텍스트에 적용된다.')
    d.save(1)

def buffers():
    d=Diagram(2,'그린 뒤에 보여 주는 더블 버퍼링','glClearColor = 색 설정  /  glClear = 실제 채우기  /  swap = 표시 전환')
    d.text(56,239,'1  SWAP 이전',28,INK,True)
    d.text(832,239,'2  SWAP 이후',28,INK,True)
    for x in [56,832]:
        d.text(x,290,'FRONT · 현재 표시',23,BLUE,True)
        d.text(x,507,'BACK · 작업 공간',23,TEAL,True)
    d.screen(56,308,490,160,BLUE,'이전 완성 화면')
    d.screen(56,525,490,160,RED,'glClear로 빨강 채우기')
    d.screen(832,308,490,160,RED,'새로 완성한 빨간 화면')
    d.screen(832,525,490,160,'#dce5ee','다음 프레임에 다시 그리기')
    d.text(1077,628,'내용 보존을 가정하지 않음',22,MUTED,False,'middle')
    d.arrow(559,607,816,397,RED,5)
    d.text(692,317,'SWAP',27,TEAL,True,'middle')
    d.text(691,351,'역할 교환',21,MUTED,False,'middle')
    d.footer('그리는 중간 과정 대신 완성된 결과를 표시한다. VSync는 표시 시점에 관한 별도 개념이다.')
    d.save(2)

def triangle():
    d=Diagram(3,'정점 세 개가 삼각형이 되기까지','CPU에서 데이터를 준비하고 GPU의 파이프라인으로 그린다')
    xs=[56,394,732,1070]
    for x,title in zip(xs,['정점 데이터','정점 셰이더','래스터화','프래그먼트 셰이더']):
        d.rect(x,225,274,313,'white',LINE,16); d.text(x+20,266,title,25,INK,True)
    pts=[(110,459),(273,459),(192,322)]
    for x,y in pts:d.circle(x,y,9,BLUE)
    d.text(77,507,'위치 · 색 등 속성',21,MUTED)
    d.poly([(438,459),(604,459),(521,322)],'none',BLUE,4)
    d.text(414,507,'클립 공간 위치 계산',21,MUTED)
    for iy in range(8):
        for ix in range(8):
            inside=iy>=1 and abs(ix-3.5)<iy*.47
            d.rect(761+ix*26,305+iy*23,23,20,'#a7dcd6' if inside else '#edf2f7')
    d.text(754,507,'프래그먼트 생성',21,MUTED)
    d.poly([(1114,459),(1280,459),(1197,322)],TEAL,TEAL)
    d.text(1090,507,'색 계산 → 검사 → 기록',20,MUTED)
    for x in [330,668,1006]:d.arrow(x+9,386,x+54,386)
    d.box(56,584,394,112,'VBO','정점 데이터 저장')
    d.box(503,584,394,112,'VAO','속성 형식과 버퍼 연결 기억',TEAL)
    d.box(950,584,394,112,'EBO','정점 인덱스 순서 저장',ORANGE)
    d.footer('GLAD는 컨텍스트를 선택한 뒤 초기화한다. VAO는 정점 데이터 자체를 복사하는 저장소가 아니다.')
    d.save(3)

def structure():
    d=Diagram(4,'파일을 나누기 전에 책임을 나눈다','삼각형을 그리는 네 클래스의 역할과 OpenGL 자원의 정리 순서')
    d.box(510,212,380,90,'main()','시작 · 반복 · 종료')
    d.box(145,370,380,90,'Window','창과 OpenGL 컨텍스트')
    d.box(875,370,380,90,'Renderer','그리기 호출과 상태',TEAL)
    d.arrow(560,305,338,367);d.arrow(840,305,1064,367)
    d.box(750,535,280,90,'ShaderProgram','셰이더 프로그램',TEAL)
    d.box(1060,535,280,90,'Mesh','VAO와 VBO',TEAL)
    d.arrow(1000,463,890,532,TEAL);d.arrow(1130,463,1200,532,TEAL)
    d.text(70,532,'종료 순서',23,INK,True)
    d.text(70,576,'GPU 자원 정리',25,TEAL,True)
    d.arrow(263,583,263,611,TEAL)
    d.text(70,646,'컨텍스트·창 제거',25,BLUE,True)
    d.footer('RAII로 자원 수명을 관리한다. GPU 자원 정리 중에는 적절한 컨텍스트가 살아 있어야 한다.')
    d.save(4)

def transforms():
    d=Diagram(5,'물체의 좌표가 화면에 표시되기까지','모델 행렬(M)로 물체를 옮기고 뷰 행렬(V)과 투영 행렬(P)로 화면에 보이는 위치를 계산한다.')
    xs=[56,394,732,1070]
    for x,title in zip(xs,['LOCAL','WORLD','VIEW','SCREEN']):
        d.rect(x,240,274,380,'white',LINE,16);d.text(x+22,283,title,26,BLUE,True)
        d.arrow(x+45,526,x+220,526,MUTED,2);d.arrow(x+45,526,x+45,342,MUTED,2)
    d.cube(140,410,68);d.cube(526,351,68);d.cube(847,390,68)
    d.poly([(1133,478),(1225,478),(1225,386),(1133,386)],'#b9ded9',TEAL)
    for x,label in [(330,'M'),(668,'V'),(1006,'P*')]:
        d.arrow(x+7,434,x+56,434);d.text(x+32,408,label,24,TEAL,True,'middle')
    for x,label in zip(xs,['물체 자체의 좌표','장면 속 위치','카메라 기준 좌표','최종 픽셀 위치']):d.text(x+20,580,label,22,MUTED)
    d.text(57,674,'* 투영 이후   클립 좌표 → w로 나누기(NDC) → 뷰포트 변환',25,TEAL,True)
    d.footer('clip = P × V × M × local   ·   열벡터에는 오른쪽 행렬부터 차례로 적용한다.')
    d.save(5)

def camera():
    d=Diagram(6,'카메라는 장면을 바라보는 기준이다','자유 시점에서 보는 방향과 이동 속도')
    d.rect(56,225,600,454,'white',LINE,16)
    d.text(80,268,'위에서 본 카메라와 시야',26,INK,True)
    d.poly([(355,600),(160,320),(550,320)],'#e1f1ef',TEAL,3)
    d.cube(291,366,58)
    d.circle(355,600,16,BLUE)
    d.arrow(355,590,355,453,BLUE,5);d.text(375,482,'앞으로 W',22,BLUE)
    d.arrow(378,600,533,600,BLUE,5);d.text(419,642,'오른쪽 D',22,BLUE)
    d.box(715,225,627,113,'View = 카메라 월드 변환의 역변환','카메라가 +X로 이동하면 장면은 뷰 공간에서 -X로',TEAL)
    d.text(740,403,'동일한 1초 동안 이동',27,INK,True)
    for y,n,label in [(470,6,'30 FPS'),(580,12,'60 FPS')]:
        d.text(740,y-20,label,23,BLUE,True)
        d.line(875,y,1290,y,TEAL,5)
        for i in range(n+1):d.circle(875+415*i/n,y,5,TEAL)
        d.text(1290,y+38,'같은 거리',20,MUTED,False,'end')
    d.footer('이동량 = 초당 속도 × deltaTime. 매 프레임 고정 거리로 움직이면 FPS에 따라 속도가 달라진다.')
    d.save(6)

def material():
    d=Diagram(11,'형상, 표면, 빛을 따로 생각한다','같은 Mesh라도 Material과 Light에 따라 다른 결과가 된다 · 예정 단계')
    for x,title in [(56,'MESH'),(501,'MATERIAL'),(946,'LIGHT')]:
        d.rect(x,226,398,366,'white',LINE,16);d.text(x+24,272,title,26,INK,True)
    d.cube(169,368,126,BLUE,False)
    for i in range(1,4):
        d.line(169+i*31.5,368,169+i*31.5,494,BLUE,1)
        d.line(169,368+i*31.5,295,368+i*31.5,BLUE,1)
    for y in range(5):
        for x in range(5):d.rect(612+x*36,333+y*36,36,36,TEAL if (x+y)%2 else '#b5e0db')
    d.circle(1040,350,29,ORANGE)
    for angle in range(0,360,45):
        a=math.radians(angle);d.line(1040+40*math.cos(a),350+40*math.sin(a),1040+58*math.cos(a),350+58*math.sin(a),ORANGE,3)
    d.line(1005,507,1290,507,INK,4)
    d.arrow(1180,503,1180,382,TEAL,4);d.text(1200,414,'법선 N',23,TEAL)
    d.arrow(1180,503,1070,383,ORANGE,4);d.text(1074,456,'빛 방향 L',20,ORANGE)
    for x,s in [(80,'정점 · 인덱스 · 법선 · UV'),(525,'색 · 텍스처 · 표면 속성'),(970,'방향 · 색 · 세기')]:d.text(x,559,s,22,MUTED)
    d.text(700,667,'형상 + 표면 + 빛 → 셰이더가 최종 색 계산',29,TEAL,True,'middle')
    d.footer('법선과 빛 방향은 같은 좌표계에서 계산한다. UV는 표면을 텍스처 위치에 연결한다.')
    d.save(11)

def editor():
    d=Diagram(7,'Qt 에디터에서 장면을 편집한다','목표 화면의 개념도 · 아직 구현되지 않은 Qt 단계')
    d.rect(56,220,1288,378,'white',LINE,14)
    d.rect(56,220,1288,44,INK)
    d.text(80,250,'OpenGL Journey Editor — 목표 레이아웃',22,'white')
    d.rect(70,279,237,303,PALE)
    d.text(89,317,'Outliner',23,INK,True)
    d.rect(82,340,211,47,'#bfdbfe',rx=8);d.text(98,371,'Cube 01',22,BLUE,True)
    d.text(98,418,'Camera',21,MUTED);d.text(98,462,'Light',21,MUTED)
    d.rect(323,279,633,303,'#e6eef3')
    d.text(344,315,'OpenGL Viewport',23,INK,True)
    for y in range(400,580,30):d.line(338,y,943,y,'#c4d4df',1)
    d.cube(582,389,105)
    d.rect(972,279,357,303,PALE)
    d.text(993,317,'Details · Transform',23,INK,True)
    for y,label in [(369,'Position   X  0   Y  0   Z  0'),(426,'Rotation   X  0   Y  0   Z  0'),(483,'Scale       X  1   Y  1   Z  1')]:
        d.rect(987,y-28,327,43,'white',LINE,5);d.text(998,y,label,20,MUTED)
    d.text(90,667,'속성 변경',26,BLUE,True);d.arrow(260,659,424,659)
    d.text(450,667,'장면 데이터',26,TEAL,True);d.arrow(648,659,840,659,TEAL)
    d.text(868,667,'update → paintGL',26,BLUE,True)
    d.footer('Qt가 이벤트 루프와 표시를 관리한다. GLFW의 while 루프와 swap을 위젯 안에 그대로 넣지 않는다.')
    d.save(7)

def assets():
    d=Diagram(8,'에셋 하나를 여러 물체가 공유한다','장면을 다시 구성하는 데 필요한 데이터 · 예정 단계')
    d.box(56,225,350,110,'model / texture 파일','상대 경로 또는 에셋 ID')
    d.box(520,225,350,110,'자원 캐시','한 번 불러와 재사용',TEAL)
    d.arrow(410,278,514,278)
    for x in [981,1096,1211]:d.cube(x,265,54)
    d.arrow(875,278,960,278,TEAL)
    d.text(990,369,'서로 다른 Transform',22,MUTED)
    d.box(56,450,350,170,'장면 데이터','에셋 ID · 위치 · 회전 · 크기')
    d.text(80,574,'재질 값 · 계층 관계',21,MUTED)
    d.box(520,450,350,170,'scene.json','실행이 끝나도 남는 정보',TEAL)
    d.arrow(410,510,514,510,TEAL);d.text(440,485,'저장',21,TEAL)
    d.arrow(514,575,410,575,BLUE);d.text(430,608,'불러오기',20,BLUE)
    d.box(980,450,364,170,'다음 실행','파일을 읽어 GPU 자원 재생성')
    d.arrow(875,531,975,531)
    d.footer('포인터 주소와 OpenGL 객체 번호는 저장하지 않는다. 재실행하면 달라질 수 있기 때문이다.')
    d.save(8)

if __name__ == '__main__':
    for generate in [setup,context,buffers,triangle,structure,transforms,camera,editor,assets,material]:
        generate()
    print('Generated 10 SVG concept diagrams.')
