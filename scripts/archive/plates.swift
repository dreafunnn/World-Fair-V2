import AppKit
import Foundation

// All titling is contemporary. Render the small set of letters separately
// so an untitled master can use the same negatives and restoration.
let base = "assets/scratch/archive/"
let lines = try String(contentsOfFile: "src/archive/labels.tsv", encoding: .utf8).split(separator: "\n")
let w = 1440, h = 306
for line in lines {
    let parts = line.split(separator: "\t").map(String.init)
    let opening = parts[0] == "01"
    let canvas = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: w, pixelsHigh: h, bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
    NSGraphicsContext.saveGraphicsState()
    NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: canvas)
    NSGradient(colors: [NSColor(white: 0.014, alpha: 0.81), NSColor(white: 0.01, alpha: 0.63), NSColor(white: 0, alpha: 0.0)], atLocations:[0.0,0.36,1.0], colorSpace: .deviceRGB)!.draw(in:NSRect(x:0,y:0,width:w,height:h), angle:90)
    func type(_ text:String, _ name:String,_ size:CGFloat,_ sp:CGFloat,_ x:CGFloat,_ y:CGFloat,_ color:NSColor) {
        let shadow = NSShadow()
        shadow.shadowColor = NSColor.black.withAlphaComponent(0.65)
        shadow.shadowOffset = NSMakeSize(0,-1.5)
        shadow.shadowBlurRadius = 3
        let s = NSAttributedString(string:text,attributes:[.font:NSFont(name:name,size:size)!, .kern:sp, .foregroundColor:color, .shadow:shadow])
        if s.size().width > 1440 - 2*x {fatalError("Title overflow \(text)")}
        s.draw(at:NSPoint(x:x,y:y))
    }
    type(parts[3].uppercased(),"AvenirNext-DemiBold",23.5,3.6,81,opening ? 158:132,NSColor(deviceRed:1,green:0.88,blue:0.66,alpha:1))
    type(parts[4],"Baskerville", opening ? 90 : 67,0,76,49,NSColor(white:0.995,alpha:1))
    NSGraphicsContext.restoreGraphicsState()
    try canvas.representation(using:.png,properties:[:])!.write(to:URL(fileURLWithPath:base+parts[0]+".png"))
}
