#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface AudioBridge : NSObject

- (BOOL)loadFile:(NSString*)path;
- (void)play;
- (void)stop;
- (void)setTempo:(float)tempo;  // tempo = 0.5x … 2.0x
- (float)progress;              // 0.0 … 1.0
- (void)seek:(float)value;       // 0.0 … 1.0

@end

NS_ASSUME_NONNULL_END
