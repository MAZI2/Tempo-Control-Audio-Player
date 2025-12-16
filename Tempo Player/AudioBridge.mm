#import "AudioBridge.h"
#import <AVFoundation/AVFoundation.h>

@interface AudioBridge ()
@property (nonatomic, strong) AVAudioPlayer *player;
@end

@implementation AudioBridge

- (BOOL)loadFile:(NSString*)path {
    NSURL *url = [NSURL fileURLWithPath:path isDirectory:NO];
    NSError *error = nil;
    _player = [[AVAudioPlayer alloc] initWithContentsOfURL:url error:&error];
    if (!_player || error) {
        NSLog(@"Failed to load file: %@, %@", path, error);
        return NO;
    }

    _player.enableRate = YES;      // allows tempo changes
    _player.rate = 1.0;
    [_player prepareToPlay];
    return YES;
}

- (void)play {
    if (_player) [_player play];
}

- (void)stop {
    if (_player) [_player stop];
}

- (void)setTempo:(float)tempo {
    if (_player) _player.rate = tempo;
}

- (float)progress {
    if (!_player) return 0.0;
    return _player.duration > 0 ? (float)(_player.currentTime / _player.duration) : 0.0;
}

- (void)seek:(float)value {
    if (_player) {
        _player.currentTime = value * _player.duration;
        if (!_player.isPlaying) [_player play]; // optional: resume immediately after seek
    }
}

@end
